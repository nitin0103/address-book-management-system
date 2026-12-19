#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

//// Initializes the address book by setting contact count to zero
void initialize(AddressBook *addressBook){

    addressBook->contactCount = 0;  //contactCount to 0

}

//load function which reads contact from file contact.txt
void loadContactsFromFile(AddressBook *addressbook){

    FILE *fptr;         //file pointer
    char line[150];     //initialize char

    fptr =fopen("contacts.txt", "r");       //open file in read mode

    if(fptr == NULL){
        printf("No contacts found...\n");   //if contact is not found in file
        return;
    }

    while(fgets(line, sizeof(line), fptr) != NULL){

        int i = addressbook->contactCount;

        if(i >= 100){
            break;
        }
        //reads contacts from file
        if(sscanf(line, "%[^|]|%[^|]|%[^\n]", 
                addressbook->contacts[i].name,
                addressbook->contacts[i].phone,
                addressbook->contacts[i].email)==3){

                    addressbook->contactCount++;
                }
    }
    fclose(fptr);

    //if contacts will found
    if(addressbook -> contactCount > 0){
        printf("%d Contacts loaded successfully...\n", addressbook->contactCount);
    }

    else{
        printf("No contacts available in file\n");
    }
}

//name validation function
int validateName(char* name){

    int i;
    for(int i=0; name[i] != '\0'; i++){

        //if contact name found special character or anything else from the alphabet then return
        if(!((name[i] >= 'A' && name[i] <= 'Z') ||
            (name[i] >= 'a' && name[i] <= 'z') ||
            (name[i] == ' ')))
        {
            return 0;
        }
    }
    return 1;
}

//mobile number validation
int validatePhone(char* phone){

    int i;
    if(strlen(phone) != 10){        //mobile number length must be 10 digits
        return 0;
    }
    //contact number must be 0 to 9 number
    for(i=0; phone[i] != '\0'; i++){

        if(phone[i] < '0' || phone[i] > '9'){

            return 0;
        }
    }
    return 1;
}

//email validation
int validateEmail(char* email){
    int i, at = 0, dot = 0;
    int len = 0, at_pos = -1, dot_pos = -1;

    while(email[len] != '\0'){
        len++;
    }

    for(int i=0; i < len; i++){
        if (email[i] == ' ' || (email[i] >='A' && email[i] <= 'Z')) //if email found space, capital letter then its not valid
        {
            return 0;
        }
        
        if(email[i] == '.' && email[i+1] == '.'){   //two dots one by one is not valid
            return 0;
        }
        
        if(email[i] == '@'){
            at++;
            at_pos = i;         //store position of @
        }

        if(email[i] == '.' && at_pos != -1){        //dot will not at first position
            dot++;
            dot_pos = i;
        }

        //validation of each char in email
        if(!((email[i] >= 'a' && email[i] <= 'z') ||
              (email[i] >= '0' && email[i] <= '9') ||
              email[i] == '@' || email[i] == '.' ||
              email[i] == '_' || email[i] == '-' ||
              email[i] == '+'))
              {
                return 0;
              }
    }

    //checks all position of email
    if(at != 1){
        return 0;
    }

    if(dot == 0){
        return 0;
    }
    if(at_pos == 0){
        return 0;
    }
    if(dot_pos <= at_pos+1){
        return 0;
    }
    if(dot_pos >= len-2){
        return 0;
    }
    if(email[0] == '.' || email[len-1] == '.'){
        return 0;
    }
    return 1;
    
}

//new contact creation function
void createContact(AddressBook *addressBook){

    do{
        printf("Enter a name: ");
        scanf(" %[^\n]", addressBook -> contacts[addressBook -> contactCount].name);

        //if name validation is not correct
        if(!validateName(addressBook -> contacts[addressBook -> contactCount].name)){
            printf("Invalid name. Please try again...\n");
        }

    }while(!validateName(addressBook -> contacts[addressBook -> contactCount].name));

    do{
        printf("Enter a phone: ");
        scanf("%s", addressBook -> contacts[addressBook -> contactCount].phone);

        //if mobile number validation is not correct
        if(!validatePhone(addressBook -> contacts[addressBook -> contactCount].phone)){
            printf("Invalid number please try again...\n");
        }
    }while(!validatePhone(addressBook -> contacts[addressBook -> contactCount].phone));

    do{
        printf("Enter a email: ");
        scanf("%s", addressBook -> contacts[addressBook -> contactCount].email);

        //if email validation is not correct
        if(!validateEmail(addressBook -> contacts[addressBook -> contactCount].email)){
            printf("Invalid email please try again...\n");
        }
    }while(!validateEmail(addressBook -> contacts[addressBook -> contactCount].email));

    addressBook -> contactCount++;

}

//search contacts from file
int searchContact(AddressBook *addressBook){

    char search[50];
    int found = 0, count = 0, choice;
    int matches[100];
    printf("Enter your choice for search contacts\n1.Name 2.Mobile Number 3.email: ");
    scanf("%d", &choice);   //search contacts using choice for name, mobile number and email

    switch(choice){

        case 1: 
            printf("Enter name to search: ");
            scanf(" %49[^\n]", search);
            break;

        case 2:
            printf("Enter mobile number to search: ");
            scanf("%49s", search);
            break;

        case 3: 
            printf("Enter email to search: ");
            scanf("%49s", search);
            break;

        default:
            printf("Invalid Choice..!\n");
            return -1;
    }

    //if contacts found of same name is greater than 1
    for(int i=0; i<addressBook->contactCount; i++){

        int match = 0;

        switch(choice){

            case 1:
                if(strstr(addressBook->contacts[i].name, search) != NULL){
                    match = 1;
                }
                    break;
                
            case 2:
                if(strstr(addressBook->contacts[i].phone, search) != NULL){
                    match = 1;
                }
                    break;

            case 3: 
                if(strstr(addressBook->contacts[i].email, search) != NULL){
                    match = 1;
                }
                    break;

        }

        //print the contacts
        if(match){

            matches[count] = i;
            count++;
            printf("\nContact %d\n", count);
            printf("Name : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            found = 1;
        }
    }
    if(!found){
            printf("\nContact not found\n");
            return -1;
    }

    if(count == 1){
    return matches[0];
}

int selected;
//use for edit contact when two contacts have same name
printf("\nEnter contact number to select: ");
scanf("%d", &selected);

if(selected < 1 || selected > count){
    printf("Invalid Selection\n");
    return -1;
}

return matches[selected - 1];
}

//edit contact function
void editContact(AddressBook *addressBook)
{
    int index, choice;
    char newValue[100];

    // Calling search function
    index = searchContact(addressBook);

    //if contact not found
    if(index == -1)
    {
        return;
    }

    //options for search contact
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Mobile Number\n");
    printf("3. Email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    //control choice of name, mobile number, email for search
    switch(choice)
    {
        case 1:
            do
            {
                printf("Enter new name: ");
                scanf(" %99[^\n]", newValue);

                if(!validateName(newValue))     //name validation
                    printf("Invalid name!\n");

            } while(!validateName(newValue));   

            strcpy(addressBook->contacts[index].name, newValue);        //use string copy function
            break;

        case 2:
            do
            {
                printf("Enter new mobile number: ");
                scanf("%99s", newValue);

                if(!validatePhone(newValue))            //phone number validation
                    printf("Invalid mobile number!\n");

            } while(!validatePhone(newValue));

            strcpy(addressBook->contacts[index].phone, newValue);
            break;

        case 3:
            do
            {
                printf("Enter new email: ");
                scanf("%99s", newValue);

                if(!validateEmail(newValue))        //email validation
                    printf("Invalid email!\n");

            } while(!validateEmail(newValue));

            strcpy(addressBook->contacts[index].email, newValue);
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    printf("\nContact updated successfully!\n");        //prompt for if edit contact is successfully done

    saveContactsToFile(addressBook);        //after edit the contact then save the contact in file
}

//delete contact function
void deleteContact(AddressBook *addressBook)
{
    int index;
    char choice;

    //if contact is not present in file 
    if(addressBook->contactCount == 0)
    {
        printf("\nNo contacts available to delete.\n");
        return;
    }

    // Search contact
    index = searchContact(addressBook);

    if(index == -1)
    {
        return;
    }

    // Display confirmation
    printf("\nAre you sure you want to delete this contact? (Y/N): ");
    scanf(" %c", &choice);

    if(choice == 'Y' || choice == 'y')
    {
        // Shift contacts to the left
        for(int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;

        printf("\nContact deleted successfully!\n");

        saveContactsToFile(addressBook);
    }
    else if(choice == 'N' || choice == 'n')     //for comfirmation to delete the contact
    {
        printf("\nContact deletion cancelled.\n");
    }
    else
    {
        printf("\nInvalid choice. Deletion cancelled.\n");
    }
}

//list of contacts 
void listContact(AddressBook *addressBook){

    //if contacts is not present
    if(addressBook -> contactCount == 0){
        printf("\nContacts not found...\n");
        return;
    }

    printf("\n=============Contact List================\n");

    for(int i=0; i<addressBook -> contactCount; i++){

        printf("\n contact %d\n", i+1);

        printf("Name: %s\n", addressBook->contacts[i].name);
        printf("Phone: %s\n", addressBook->contacts[i].phone);
        printf("Email: %s\n", addressBook->contacts[i].email);
    }

    printf("\n==========================================\n");

}

//save contacts in contact.txt file
void saveContactsToFile(AddressBook *addressBook){

    FILE *fptr;
    // char ch;
    fptr = fopen("contacts.txt", "w");

    if(fptr == NULL){
        return;
    }

    for(int i=0; i < addressBook->contactCount; i++){
        fprintf(fptr, "%s|%s|%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
        
        }

        fclose(fptr);

        printf("Contacts saved successfully\n");
    
}

//exit function
void saveAndExit(AddressBook *addressBook){
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}
