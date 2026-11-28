/*------------------------------------------------------------
4. searchcontact.c
------------------------------------------------------------

searchContact()  :->Displays the search menu.
                  ->Checks whether address book is empty.
                  ->Allows user to search by name, mobile number, or email.
                  ->Returns to Main Menu when option 4 is selected.

Search Menu      :->1. Search by name
                  ->2. Search by mobile number
                  ->3. Search by email
                  ->4. Exit search

                  ->If user enters 1:
                    search_name() is called.

                  ->If user enters 2:
                    search_mobile() is called.

                  ->If user enters 3:
                    search_email() is called.

                  ->If user enters 4:
                    Search operation stops.
                    Program returns to Main Menu.

search_name()    :->Searches contacts using name.
                  ->Allows partial name search.
                  ->Search is case-insensitive.
                  ->Displays all matching contacts.

Example          :->Enter name to search: ravi

                    Name: Ravi Kumar
                    Mobile: 9876543210
                    Email: ravikumar@gmail.com

search_mobile()  :->Searches contacts using mobile number.
                  ->Allows partial mobile number search.
                  ->Displays all matching contacts.

search_email()   :->Searches contacts using email ID.
                  ->Allows partial email search.
                  ->Search is case-insensitive.
                  ->Displays all matching contacts.

printContact()   :->Prints name, mobile number, and email ID of one contact.

containsIgnoreCase()
                 :->Checks whether entered search text exists in contact data.
                  ->Ignores uppercase and lowercase differences.

                  ->If contact is not found:
                    Displays “Contact not found!”.*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

// Checks whether query occurs in text without case sensitivity.
static int containsIgnoreCase(const char *text, const char *query)
{
    size_t queryLength = strlen(query);

    if (queryLength == 0)
    {
        return 0;
    }

    for (; *text != '\0'; text++)
    {
        size_t i = 0;

        while (i < queryLength &&
               text[i] != '\0' &&
               tolower((unsigned char)text[i]) ==
               tolower((unsigned char)query[i]))
        {
            i++;
        }

        if (i == queryLength)
        {
            return 1;
        }
    }

    return 0;
}

// Prints one contact.
void printContact(struct contact *contact)
{
    printf("\nName: %s\n", contact->name);
    printf("Mobile: %s\n", contact->mobile);
    printf("Email: %s\n", contact->email);
}

// Searches contacts by name.
void search_name(struct Addressbook *addressbook)
{
    char name[50];
    int found = 0;

    printf("Enter name to search: ");
    scanf(" %49[^\n]", name);

    for (int i = 0; i < addressbook->count; i++)
    {
        if (containsIgnoreCase(addressbook->contact[i].name, name))
        {
            printContact(&addressbook->contact[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("Contact not found!\n");
    }
}

// Searches contacts by mobile number.
void search_mobile(struct Addressbook *addressbook)
{
    char mobile[20];
    int found = 0;

    printf("Enter mobile number to search: ");
    scanf(" %19[^\n]", mobile);

    for (int i = 0; i < addressbook->count; i++)
    {
        if (containsIgnoreCase(addressbook->contact[i].mobile, mobile))
        {
            printContact(&addressbook->contact[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("Contact not found!\n");
    }
}

// Searches contacts by email.
void search_email(struct Addressbook *addressbook)
{
    char email[50];
    int found = 0;

    printf("Enter email to search: ");
    scanf(" %49[^\n]", email);

    for (int i = 0; i < addressbook->count; i++)
    {
        if (containsIgnoreCase(addressbook->contact[i].email, email))
        {
            printContact(&addressbook->contact[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("Contact not found!\n");
    }
}

// Shows search choices and exits with option 4.
void searchContact(struct Addressbook *addressbook)
{
    int choice;

    if (addressbook->count == 0)
    {
        printf("Addressbook is empty.\n");
        return;
    }

    do
    {
        printf("\nSearch Menu\n");
        printf("1. Search by name\n");
        printf("2. Search by mobile number\n");
        printf("3. Search by email\n");
        printf("4. Exit search\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Enter 1 to 4.\n");

            while (getchar() != '\n')
            {
            }

            continue;
        }

        if (choice == 1)
        {
            search_name(addressbook);
        }
        else if (choice == 2)
        {
            search_mobile(addressbook);
        }
        else if (choice == 3)
        {
            search_email(addressbook);
        }
        else if (choice == 4)
        {
            printf("Returning to main menu.\n");
        }
        else
        {
            printf("Invalid choice. Enter 1 to 4.\n");
        }

    } while (choice != 4);
}