#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACT 100

typedef struct{

    char name[50];  //stores contact name
    char phone[20]; //stores contact number
    char email[50]; //stores contact email
} Contact;

typedef struct {

    Contact contacts[MAX_CONTACT];  //array to store contacts
    int contactCount;       //currently stores the contact count
}AddressBook;

//functions declaration

void createContact(AddressBook *addressBook);
// Returns the actual array index of the selected contact
// Returns -1 if no matching contact is found or selection is invalid
int searchContact(AddressBook *addressBook); 
//edit the details of the contact       
void editContact(AddressBook *addressBook);
//delete the selected the contact
void deleteContact(AddressBook *addressBook);
//list of contacts
void listContact(AddressBook *addressBook);
// Initializes the address book by setting contact count to zero
void initialize(AddressBook *addressBook);
//loads contacts from file
void loadContactsFromFile(AddressBook *addresBook);
//saves all contacts into the file
void saveContactsToFile(AddressBook *addressBook);
//validate the contact name
int validateName(char *name);

#endif