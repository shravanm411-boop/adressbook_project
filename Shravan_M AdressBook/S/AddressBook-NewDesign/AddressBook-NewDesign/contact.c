//====================================  P R O J E C T - 1  ==============================================
/*
Student Details :

Name: Shravan M
addmission no: int26001_191
Subject: C Programming 
Start date: 28 / 03 / 2026
End date: 01 / 04 / 2026

*/

/*
Description:

=> The Address Book Management System is a console-based application developed in C that enables efficient 
  storage and management of contact details. The system allows users to add, view, search, edit, and delete 
  contacts, ensuring easy organization of personal or professional information.

=> It uses structures and file handling to store contact details such as name, mobile number, and email, with 
   proper validation to maintain data accuracy. Contacts are maintained in sorted order, improving readability and 
   search efficiency. The application supports multiple search options, including name, mobile number, and email, 
   making it user-friendly and flexible.

=> This project demonstrates the practical implementation of data structures, string manipulation, modular 
   programming, and file operations in C, providing a real-world solution for contact management.
*/
#include<stdio.h>
#include <stdlib.h>   // for exit(), memory functions
#include <string.h>   // for string handling functions
#include "contact.h"  // user-defined header file
#include <ctype.h>    // for tolower()

/* ===== FUNCTION DECLARATIONS ===== */
int search_by_name(AddressBook *addressBook);     // declare search by name
int search_by_mobile(AddressBook *addressBook);   // declare search by mobile
int search_by_email(AddressBook *addressBook);    // declare search by email

/* ================= LIST CONTACTS ================= */
void listContacts(AddressBook *addressBook) 
{
    if(addressBook->contactCount == 0) // check if empty
    {
        printf("No contacts available.\n"); // print message
        return; // exit function
    }

    printf("\nName\t\tPhone\t\tEmail\n"); // header
    printf("--------------------------------------------------\n"); // separator

    for(int i = 0; i < addressBook->contactCount; i++) // loop through contacts
    {
        printf("%-15s %-12s %-25s\n", 
            addressBook->contacts[i].name,   // print name
            addressBook->contacts[i].phone,  // print phone
            addressBook->contacts[i].email); // print email
    }
}

/* ================= INITIALIZE ================= */
void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0; // initialize count
}

/* ================= SAVE AND EXIT ================= */
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // save contacts
    exit(EXIT_SUCCESS); // exit program
}

/* ================= VALIDATION ================= */
int validate_name(char *name)
{
    while(*name) // loop through string
    {
        if((*name >= 'a' && *name <= 'z') || 
           (*name >= 'A' && *name <= 'Z') || 
           *name == ' ' || *name == '.') // valid characters
            name++; // move pointer
        else
            return 1; // invalid
    }
    return 0; // valid
}

int validate_mobile(char *mobile)
{
    int i;
    for (i = 0; mobile[i] != '\0'; i++) // loop
    {
        if (!(mobile[i] >= '0' && mobile[i] <= '9')) // check digit
            return 0;
    }
    return (i == 10); // must be 10 digits
}

int validate_mail(char *mail)
{
    int at_pos = -1, dot_pos = -1; // positions

    if (mail[0] >= '0' && mail[0] <= '9') // first char check
        return 0;

    for (int i = 0; mail[i] != '\0'; i++)
    {
        if (mail[i] == ' ') // no space allowed
            return 0;

        char ch = mail[i];

        if (!((ch >= 'a' && ch <= 'z') || 
              (ch >= '0' && ch <= '9') || 
               ch == '@' || ch == '.')) // allowed chars
            return 0;

        if (ch == '@') // check '@'
        {
            if (at_pos != -1)
                return 0;
            at_pos = i;
        }

        if (ch == '.' && at_pos != -1)
            dot_pos = i;
    }

    if (at_pos <= 0 || dot_pos <= at_pos + 1 || mail[dot_pos + 1] == '\0')
        return 0;

    return 1;
}

int isDuplicateMobile(AddressBook *addressBook, char *mobile)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, mobile) == 0) // compare
        {
            return 1;
        }
    }
    return 0;
}

int isDuplicateEmail(AddressBook *addressBook, char *mail)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, mail) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/* ================= CREATE CONTACT ================= */
void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= 100) // limit check
    {
        printf("Address book is full!\n");
        return;
    }

    char name[20], mobile[11], mail[30]; // variables

    while(1)
    {
        printf("Enter name: ");
        scanf(" %[^\n]", name);

        if(validate_name(name) == 0) break;
        printf("Invalid name\n");
    }

    while(1)
    {
        printf("Enter mobile: ");
        scanf(" %[^\n]", mobile);

        if(!validate_mobile(mobile))
        {
            printf("Invalid mobile\n");
            continue;
        }

        if(isDuplicateMobile(addressBook, mobile))
        {
            printf("Mobile already exists\n");
            continue;
        }

        break;
    }

    while(1)
    {
        printf("Enter email: ");
        scanf(" %[^\n]", mail);

        if(!validate_mail(mail))
        {
            printf("Invalid email\n");
            continue;
        }

        if(isDuplicateEmail(addressBook, mail))
        {
            printf("Email already exists\n");
            continue;
        }

        break;
    }

    strcpy(addressBook->contacts[addressBook->contactCount].name, name); // store name
    strcpy(addressBook->contacts[addressBook->contactCount].phone, mobile); // store phone
    strcpy(addressBook->contacts[addressBook->contactCount].email, mail); // store email

    addressBook->contactCount++; // increment

    printf("Contact added successfully!\n");
}

/* ================= SEARCH CONTACT ================= */
void searchContact(AddressBook *addressBook)
{
    int choice;

    printf("\nSearch Contact By:\n");
    printf("1. Name\n2. Mobile\n3. Email\n");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1: search_by_name(addressBook); break;
        case 2: search_by_mobile(addressBook); break;
        case 3: search_by_email(addressBook); break;
        default: printf("Invalid choice\n");
    }
}

void toLowerCase(char *str)
{
    for(int i = 0; str[i]; i++)
    {
        str[i] = tolower(str[i]); // convert to lowercase
    }
}

/* ================= SEARCH FUNCTIONS ================= */
int search_by_name(AddressBook *addressBook)
{
    char name[30], tempName[30];
    int found = 0;

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    toLowerCase(name); // normalize input

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        strcpy(tempName, addressBook->contacts[i].name); // copy
        toLowerCase(tempName); // convert

        if(strstr(tempName, name)) // substring match
        {
            printf("%-15s %-12s %-25s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
        }
    }

    if(!found)
        printf("No contact found\n");

    return found;
}

int search_by_mobile(AddressBook *addressBook)
{
    char mobile[11];
    printf("Enter mobile: ");
    scanf(" %[^\n]", mobile);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, mobile) == 0)
        {
            printf("%-15s %-12s %-25s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            return i;
        }
    }

    printf("No contact found\n");
    return -1;
}

int search_by_email(AddressBook *addressBook)
{
    char email[30];
    printf("Enter email: ");
    scanf(" %[^\n]", email);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("%-15s %-12s %-25s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            return i;
        }
    }

    printf("No contact found\n");
    return -1;
}

/* ================= EDIT CONTACT ================= */
void editContact(AddressBook *addressBook)
{
    char name[30], tempName[30];
    int indices[100];
    int count = 0;

    printf("Enter name to search: ");
    scanf(" %[^\n]", name);

    toLowerCase(name);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        strcpy(tempName, addressBook->contacts[i].name);
        toLowerCase(tempName);

        if(strstr(tempName, name))
        {
            printf("%d. %-15s %-12s %-25s\n", count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            indices[count] = i;
            count++;
        }
    }

    if(count == 0)
    {
        printf("No contact found\n");
        return;
    }

    int index;

    if(count == 1)
    {
        index = indices[0];
        printf("Only one contact found. Editing directly...\n");
    }
    else
    {
        int choiceIndex;
        printf("Select contact (1-%d): ", count);
        scanf("%d", &choiceIndex);

        if(choiceIndex < 1 || choiceIndex > count)
        {
            printf("Invalid selection\n");
            return;
        }

        index = indices[choiceIndex - 1];
    }

    int choice;
    do
    {
        printf("\n--- Edit Menu ---\n");
        printf("1. Name\n2. Mobile\n3. Email\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            char newName[30];
            printf("Enter new name: ");
            scanf(" %[^\n]", newName);
            strcpy(addressBook->contacts[index].name, newName);
        }
        else if(choice == 2)
        {
            char mobile[11];
            printf("Enter new mobile: ");
            scanf(" %[^\n]", mobile);
            strcpy(addressBook->contacts[index].phone, mobile);
        }
        else if(choice == 3)
        {
            char mail[30];
            printf("Enter new email: ");
            scanf(" %[^\n]", mail);
            strcpy(addressBook->contacts[index].email, mail);
        }
        else if(choice == 4)
        {
            printf("Exiting edit menu...\n");
        }
        else
        {
            printf("Invalid choice\n");
        }

    } while(choice != 4);

    printf("Updated successfully!\n");
}

/* ================= DELETE CONTACT ================= */
void deleteContact(AddressBook *addressBook)
{
    char name[30], tempName[30];
    int indices[100];
    int count = 0;

    printf("Enter name to search: ");
    scanf(" %[^\n]", name);

    toLowerCase(name);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        strcpy(tempName, addressBook->contacts[i].name);
        toLowerCase(tempName);

        if(strstr(tempName, name))
        {
            printf("%d. %-15s %-12s %-25s\n",
                   count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            indices[count] = i;
            count++;
        }
    }

    if(count == 0)
    {
        printf("No contact found\n");
        return;
    }

    int index;

    if(count == 1)
    {
        index = indices[0];

        int option;
        printf("\n1. Delete\n2. Cancel\nEnter choice: ");
        scanf("%d", &option);

        if(option != 1)
        {
            printf("Deletion cancelled\n");
            return;
        }
    }
    else
    {
        int choice;
        printf("Select contact to delete (1-%d): ", count);
        scanf("%d", &choice);

        if(choice < 1 || choice > count)
        {
            printf("Invalid choice\n");
            return;
        }

        index = indices[choice - 1];
    }

    char confirm;
    printf("Are you sure you want to delete %s? (y/n): ",
           addressBook->contacts[index].name);
    scanf(" %c", &confirm);

    if(confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled\n");
        return;
    }

    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}

/* ================= FILE HANDLING ================= */
void saveContactsToFile(AddressBook *addressBook)
{
    FILE* fptr = fopen("contacts.txt", "w"); // open file

    fprintf(fptr, "#%d\n", addressBook->contactCount); // store count

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }
    fclose(fptr); // close file
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE* fptr = fopen("contacts.txt", "r"); // open file

    fscanf(fptr, "#%d\n", &(addressBook->contactCount)); // read count

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,]", addressBook->contacts[i].name); // read name
        getc(fptr); // skip comma

        fscanf(fptr, "%[^,]", addressBook->contacts[i].phone); // read phone
        getc(fptr); // skip comma

        fscanf(fptr, "%s\n", addressBook->contacts[i].email); // read email
    }
    fclose(fptr); // close file
}