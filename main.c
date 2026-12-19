
#include <stdio.h>
#include "contact.h"

int main()
{
    int choice;
    AddressBook addressBook;    //addressbook structure variable

    initialize(&addressBook);   //initialize addressbook
    loadContactsFromFile(&addressBook); //loads previously save contacts from the file

    //display menu
    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List All Contact\n");
        printf("6. Save Contacts\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");

        //read users menu choice
        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while(getchar() != '\n');

            continue;
        }

        //perform operation based on users choice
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
                listContact(&addressBook);
                break;

            case 6:
                saveContactsToFile(&addressBook);
                break;

            case 7:
                saveContactsToFile(&addressBook);
                printf("Exiting address book...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while(choice != 7);

    return 0;
}
