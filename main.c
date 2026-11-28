/*Name             : Gunduluru Poorna Sai
Date             : 29/07/2026

Project Name     : Address Book Management System

Description      : This project is a C language based Address Book application.
                   It is used to create, search, edit, delete, display,
                   save, and load contact details.

------------------------------------------------------------
1. main.c
------------------------------------------------------------

main()           :->Program execution starts from this function.
                  ->Initializes the Addressbook structure.
                  ->Calls loadcontact() to load saved contacts from contact.csv.
                  ->Displays the main menu.
                  ->Calls the required function based on user choice.
                  ->Calls savecontact() before exiting the program.

Main Menu        :->1. Create contact
                  ->2. Search contact
                  ->3. Edit contact
                  ->4. Delete contact
                  ->5. Display all contacts
                  ->6. Exit

                  ->If user enters 1:
                    createContact() is called.

                  ->If user enters 2:
                    searchContact() is called.

                  ->If user enters 3:
                    editContact() is called.

                  ->If user enters 4:
                    deleteContact() is called.

                  ->If user enters 5:
                    displayallContacts() is called.

                  ->If user enters 6:
                    Contacts are saved into contact.csv.
                    Program ends after displaying Thank you message.

*/

#include <stdio.h>
#include "contact.h"

int main()
{
    struct Addressbook addressbook;
    int choice;

    /* Program start saved contacts loaded */
    addressbook.count = 0;
    loadcontact(&addressbook);

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. Display all contacts\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Enter a number from 1 to 6.\n");

            while (getchar() != '\n')
            {
            }

            continue;
        }

        getchar();

        switch (choice)
        {
            case 1:
                createContact(&addressbook);
                break;

            case 2:
                searchContact(&addressbook);
                break;

            case 3:
                editContact(&addressbook);
                break;

            case 4:
                deleteContact(&addressbook);
                break;

            case 5:
                displayallContacts(&addressbook);
                break;

            case 6:
                /* Exit before saving*/
                savecontact(&addressbook);
                printf("Contacts saved successfully.\n");
                printf("Thank you!!!\n");
                break;

            default:
                printf("Invalid choice. Choose between 1 and 6.\n");
        }

    } while (choice != 6);

    return 0;
}