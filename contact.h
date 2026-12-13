#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount; 
} AddressBook;
Z
//creates a new contact and adds it to the address book
void createContact(AddressBook *addressBook);
//searches for a contact by name, phone or email and displays the contact details if found
void searchContact(AddressBook *addressBook);
//searches for a existing contactand update its details with new name, phone and email provided by the user
void editContact(AddressBook *addressBook);
//Searches for a existing contact remove the selected contact from the address book
void deleteContact(AddressBook *addressBook);
//displays all contacts in the address book in a tabular format
void listContacts(AddressBook *addressBook);
//Initialize the address book by setting the contact count to 0 and loading contacts from a file
void initialize(AddressBook *addressBook);
//saves the current contatacts in the address book to a file and exits the program
void saveContactsToFile(AddressBook *AddressBook);

// validation functions for name, phone and email
int validate_name(char *str);
int validate_phone(char *str);
int validate_email(char *str);  

// check whether the phone number is not already present in the address book
int is_unique_phone(AddressBook *addressBook,char *str);
int is_unique_email(AddressBook *addressBook,char *str);

//searches for a contact by name, phone or email and returns the index of the contact if found, otherwise returns -1
int search_by_name(AddressBook *addressBook);
int search_by_phone(AddressBook *addressBook);
int search_by_email(AddressBook *addressBook);

#endif
