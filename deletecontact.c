/*------------------------------------------------------------
6. deletecontact.c
------------------------------------------------------------

deleteContact()  :->Deletes a selected contact.
                  ->Checks whether address book is empty.
                  ->Allows deletion by name, mobile number, or email ID.
                  ->Displays matching contacts with serial numbers.
                  ->User selects one contact.
                  ->Asks yes/no confirmation before deleting.
                  ->Shifts remaining contacts after deletion.
                  ->Decreases contact count by one.

Delete Menu      :->1. Delete by name
                  ->2. Delete by mobile number
                  ->3. Delete by email
                  ->4. Exit delete

                  ->If user enters 1:
                    Program asks contact name.

                  ->If user enters 2:
                    Program asks mobile number.

                  ->If user enters 3:
                    Program asks email ID.

                  ->If user enters 4:
                    Delete operation stops.
                    Program returns to Main Menu.

                  ->If user enters yes for confirmation:
                    Selected contact is deleted.

                  ->If user enters no for confirmation:
                    Contact is not deleted.
                    Program continues in Delete Menu.

Example          :->Enter name: Ravi Kumar
                  ->1. Name: Ravi Kumar | Mobile: 9876543210 | Email: ravikumar@gmail.com
                  ->Select contact number (0 to cancel): 1
                  ->Delete this contact? (yes/no): yes
                  ->Contact deleted successfully.

clearInputBuffer()
                 :->Clears invalid input from keyboard buffer.

*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

// Clears invalid input from the keyboard buffer.
static void clearInputBuffer(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
}

// Deletes a selected contact after yes/no confirmation.
void deleteContact(struct Addressbook *addressbook)
{
    int choice;
    int selectedNumber;
    int selectedIndex;
    int matches[100];
    int matchCount;
    char value[50];
    char confirmation[10];

    if (addressbook->count == 0)
    {
        printf("Addressbook is empty.\n");
        return;
    }

    do
    {
        printf("\nDelete Menu\n");
        printf("1. Delete by name\n");
        printf("2. Delete by mobile number\n");
        printf("3. Delete by email\n");
        printf("4. Exit delete\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Enter a number from 1 to 4.\n");
            clearInputBuffer();
            continue;
        }

        if (choice == 4)
        {
            printf("Returning to main menu.\n");
            return;
        }

        if (choice < 1 || choice > 3)
        {
            printf("Invalid choice. Enter a number from 1 to 4.\n");
            continue;
        }

        if (choice == 1)
        {
            printf("Enter name: ");
        }
        else if (choice == 2)
        {
            printf("Enter mobile number: ");
        }
        else
        {
            printf("Enter email: ");
        }

        scanf(" %49[^\n]", value);

        matchCount = 0;

        for (int i = 0; i < addressbook->count; i++)
        {
            char *field;

            if (choice == 1)
            {
                field = addressbook->contact[i].name;
            }
            else if (choice == 2)
            {
                field = addressbook->contact[i].mobile;
            }
            else
            {
                field = addressbook->contact[i].email;
            }

            if (strcmp(field, value) == 0)
            {
                matches[matchCount] = i;

                printf("%d. Name: %s | Mobile: %s | Email: %s\n",
                       matchCount + 1,
                       addressbook->contact[i].name,
                       addressbook->contact[i].mobile,
                       addressbook->contact[i].email);

                matchCount++;
            }
        }

        if (matchCount == 0)
        {
            printf("Contact not found!\n");
            continue;
        }

        printf("Select contact number (0 to cancel): ");

        if (scanf("%d", &selectedNumber) != 1)
        {
            printf("Invalid contact selection.\n");
            clearInputBuffer();
            continue;
        }

        if (selectedNumber == 0)
        {
            continue;
        }

        if (selectedNumber < 1 || selectedNumber > matchCount)
        {
            printf("Invalid contact selection.\n");
            continue;
        }

        selectedIndex = matches[selectedNumber - 1];

        do
        {
            printf("Delete this contact? (yes/no): ");
            scanf(" %9s", confirmation);

            for (int i = 0; confirmation[i] != '\0'; i++)
            {
                confirmation[i] =
                    (char)tolower((unsigned char)confirmation[i]);
            }

            if (strcmp(confirmation, "yes") != 0 &&
                strcmp(confirmation, "no") != 0)
            {
                printf("Error: Please enter yes or no.\n");
            }

        } while (strcmp(confirmation, "yes") != 0 &&
                 strcmp(confirmation, "no") != 0);

        if (strcmp(confirmation, "no") == 0)
        {
            printf("Delete cancelled.\n");
            continue;
        }

        for (int i = selectedIndex;
             i < addressbook->count - 1;
             i++)
        {
            addressbook->contact[i] =
                addressbook->contact[i + 1];
        }

        addressbook->count--;

        printf("Contact deleted successfully.\n");

    } while (1);
}