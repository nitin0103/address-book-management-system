#ifndef FILE_H
#define FILE_H

//access contact.h to access Addressbook structure
#include "contact.h"

// Saves all contact details from the address book into contacts.txt
void saveContactsToFile(AddressBook *addressBook);

// Loads previously saved contact details from contacts.txt
// and stores them in the address book
void loadContactsFromFile(AddressBook *addressBook);

#endif
