#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

void listContacts(AddressBook *addressBook)
{
    // Sort contacts by name and display all contacts in table format
    for(int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(int j = i + 1; j < addressBook->contactCount; j++)
        {
            if(strcmp(addressBook->contacts[i].name,
                      addressBook->contacts[j].name) > 0)
            {
                Contact temp;
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    printf("\n");
    printf("+------------------------------------------------------------+\n");
    printf("|                    CONTACT LIST                            |\n");
    printf("+------------------------------------------------------------+\n");
    printf("| %-20s | %-12s | %-20s |\n",
           "NAME", "PHONE", "EMAIL");
    printf("+------------------------------------------------------------+\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-20s | %-12s | %-20s |\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("+------------------------------------------------------------+\n");
}

// Initializes the contact count 0 and loads contacts from the file
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

// saves all contacts to the file and terminates the program
void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}

//Check  Whether the name contains only alphabets, spaces and dots
int validate_name(char *str)
{
    for(int i = 0; str[i] != '\0'; i++)
    {
        if(!((str[i] >= 'A' && str[i] <= 'Z') ||
             (str[i] >= 'a' && str[i] <= 'z') ||
             str[i] == ' ' ||
             str[i] == '.'))
        {
            return 0;
        }
    }

    return 1;
}

//check whether the phone number is not already present in the address book and contains only digits and has a length of 10
int validate_phone(char *str)
{
    if(strlen(str) != 10)
        return 0;

    for(int i = 0; str[i] != '\0'; i++)
    {
        if(!(str[i] >= '0' && str[i] <= '9'))
        {
            return 0;
        }
    }

    return 1;
}

int validate_email(char *str)
{
    if(strlen(str) < 5)
        return 0;

    int count = 0;

    for(int i = 0; str[i] != '\0'; i++)
    {
        if(str[i] == '@')
        {
            if(i == 0)
                return 0;

            count++;
        }

        if(count > 1)
            return 0;
    }

    if(count != 1)
        return 0;

    if(str[0] == '.')
        return 0;

    if(str[strlen(str) - 1] == '.')
        return 0;

    for(int i = 0; str[i] != '\0'; i++)
    {
        if(!((str[i] >= 'A' && str[i] <= 'Z') ||
             (str[i] >= 'a' && str[i] <= 'z') ||
             (str[i] >= '0' && str[i] <= '9') ||
             str[i] == '@' ||
             str[i] == '.'))
        {
            return 0;
        }
    }

    return 1;
}
//check whether the phone number is not already present in the address book
int is_unique_phone(AddressBook *addressBook, char *str)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, str) == 0)
            return 0;
    }

    return 1;
}

//check whether the email is not already present in the address book
int is_unique_email(AddressBook *addressBook, char *str)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, str) == 0)
            return 0;
    }

    return 1;
}

//Get name,phone and email from user and add it to the address book 
void createContact(AddressBook *addressBook)
{
    char name[30], phone[11], email[30];
    int res;

    printf("\n");
    printf("+------------------------------------------+\n");
    printf("|              CREATE CONTACT              |\n");
    printf("+------------------------------------------+\n");

    do
    {
        printf("Enter the name  : ");
        scanf(" %[^\n]", name);

        res = validate_name(name);

        if(res == 0)
            printf("Invalid name! Try again.\n");

    } while(res == 0);

    do
    {
        printf("Enter the phone : ");
        scanf("%s", phone);

        res = validate_phone(phone) &&
              is_unique_phone(addressBook, phone);

        if(res == 0)
            printf("Invalid phone! Try again.\n");

    } while(res == 0);

    do
    {
        printf("Enter the email : ");
        scanf(" %[^\n]", email);

        res = validate_email(email) &&
              is_unique_email(addressBook, email);

        if(res == 0)
            printf("Invalid email! Try again.\n");

    } while(res == 0);

    int ind = addressBook->contactCount;

    strcpy(addressBook->contacts[ind].name, name);
    strcpy(addressBook->contacts[ind].phone, phone);
    strcpy(addressBook->contacts[ind].email, email);

    addressBook->contactCount++;

    printf("Contact added successfully!\n");
}

//searches for a contact by name, phone or email and displays the contact details if found
void searchContact(AddressBook *addressBook)
{
    int choice;
    int ind;

    printf("\n");
    printf("+------------------------------------------+\n");
    printf("|              SEARCH CONTACT              |\n");
    printf("+------------------------------------------+\n");
    printf("|                                          |\n");
    printf("|   1. Search by name                      |\n");
    printf("|   2. Search by phone                     |\n");
    printf("|   3. Search by email                     |\n");
    printf("|                                          |\n");
    printf("+------------------------------------------+\n");

    printf("Enter your choice : ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            ind = search_by_name(addressBook);
            break;

        case 2:
            ind = search_by_phone(addressBook);
            break;

        case 3:
            ind = search_by_email(addressBook);
            break;

        default:
            printf("Invalid choice\n");
            return;
    }

    if(ind == -1)
    {
        printf("Contact not found\n");
        return;
    }

    printf("Contact found\n");
    printf("Name  : %s\n", addressBook->contacts[ind].name);
    printf("Phone : %s\n", addressBook->contacts[ind].phone);
    printf("Email : %s\n", addressBook->contacts[ind].email);
}

//searches for a contact by name, phone or email and returns the index of the contact if found, otherwise returns -1
int search_by_name(AddressBook *addressBook)
{
    char str[30];
    int count = 0;
    int ind = -1;

    printf("Enter the name : ");
    scanf(" %[^\n]", str);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, str) == 0)
        {
            count++;
            ind = i;
        }
    }

    if(count > 1)
    {
        printf("Multiple contact found\n");
        printf("Searching using phone number\n");

        return search_by_phone(addressBook);
    }

    return ind;
}

int search_by_phone(AddressBook *addressBook)
{
    char str[11];

    printf("Enter the phone : ");
    scanf("%s", str);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, str) == 0)
            return i;
    }

    return -1;
}

int search_by_email(AddressBook *addressBook)
{
    char str[30];

    printf("Enter email : ");
    scanf(" %[^\n]", str);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, str) == 0)
            return i;
    }

    return -1;
}

//searches for a existing contactand update its details with new name, phone and email provided by the user
void editContact(AddressBook *addressBook)
{
    int choice;
    int ind;

    printf("\n");
    printf("+------------------------------------------+\n");
    printf("|               EDIT CONTACT               |\n");
    printf("+------------------------------------------+\n");
    printf("|                                          |\n");
    printf("|   1. Edit by name                        |\n");
    printf("|   2. Edit by phone                       |\n");
    printf("|   3. Edit by email                       |\n");
    printf("|                                          |\n");
    printf("+------------------------------------------+\n");

    printf("Enter your choice : ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            ind = search_by_name(addressBook);
            break;

        case 2:
            ind = search_by_phone(addressBook);
            break;

        case 3:
            ind = search_by_email(addressBook);
            break;

        default:
            printf("Invalid choice\n");
            return;
    }

    if(ind == -1)
    {
        printf("Contact not found\n");
        return;
    }

    printf("Enter new name : ");
    scanf(" %[^\n]", addressBook->contacts[ind].name);

    printf("Enter new phone : ");
    scanf("%10s", addressBook->contacts[ind].phone);

    printf("Enter new email : ");
    scanf(" %[^\n]", addressBook->contacts[ind].email);

    printf("Contact updated successfully!\n");
}

//Searches for a existing contact
void deleteContact(AddressBook *addressBook)
{
    int choice;
    int ind;

    printf("\n");
    printf("+------------------------------------------+\n");
    printf("|              DELETE CONTACT              |\n");
    printf("+------------------------------------------+\n");
    printf("|                                          |\n");
    printf("|   1. Delete by name                      |\n");
    printf("|   2. Delete by phone                     |\n");
    printf("|   3. Delete by email                     |\n");
    printf("|                                          |\n");
    printf("+------------------------------------------+\n");

    printf("Enter your choice : ");
    scanf("%d", &choice);
    while(getc(stdin)!='\n');

    switch(choice)
    {
        case 1:
            ind = search_by_name(addressBook);
            break;

        case 2:
            ind = search_by_phone(addressBook);
            break;

        case 3:
            ind = search_by_email(addressBook);
            break;

        default:
            printf("Invalid choice\n");
            return;
    }

    if(ind == -1)
    {
        printf("Contact not found\n");
        return;
    }

    for(int i = ind; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}