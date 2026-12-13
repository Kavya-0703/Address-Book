#include <stdio.h>
#include <stdlib.h>
#include "contact.h"

//Runs ghe address book application and displays the menu to the user
int main()
{
    int choice;
    AddressBook addressBook;//datatype ,variable declaration

    addressBook.contactCount = 0;
    initialize(&addressBook);// Load contacts from file

    do
    {
        printf("\n");
        printf("+------------------------------------------+\n");
        printf("|              ADDRESS BOOK                |\n");
        printf("+------------------------------------------+\n");
        printf("|                                          |\n");
        printf("|   1. Create contact                      |\n");
        printf("|   2. Search contact                      |\n");
        printf("|   3. Edit contact                        |\n");
        printf("|   4. Delete contact                      |\n");
        printf("|   5. List all contacts                   |\n");
        printf("|   6. Save and Exit                       |\n");
        printf("|   7. Exit                                |\n");
        printf("|                                          |\n");
        printf("+------------------------------------------+\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createContact(&addressBook);
                break;

            case 2:
                searchContact(&addressBook);
                break;

            case 3:
                editContact(&addressBook);
                break;

            case 4:
                deleteContact(&addressBook);
                break;

            case 5:
                listContacts(&addressBook);
                break;

            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;

            case 7:
                printf("Exiting without saving!\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while(choice != 6);

    return 0;
}