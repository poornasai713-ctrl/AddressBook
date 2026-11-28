/*------------------------------------------------------------
5. editcontact.c
------------------------------------------------------------

editContact()    :->Edits an existing contact.
                  ->Checks whether address book is empty.
                  ->Allows editing name, mobile number, or email ID.
                  ->Validates newly entered value.
                  ->Does not allow duplicate name, mobile number, or email ID.

Edit Menu        :->1. Edit name
                  ->2. Edit mobile number
                  ->3. Edit email
                  ->4. Exit edit

                  ->If user enters 1:
                    Program asks current name and new name.

                  ->If user enters 2:
                    Program asks current mobile number and new mobile number.

                  ->If user enters 3:
                    Program asks current email and new email.

                  ->If user enters 4:
                    Edit operation stops.
                    Program returns to Main Menu.

Example          :->Enter your choice: 2
                  ->Enter current mobile number: 9876543210
                  ->Enter new mobile number: 9123456789
                  ->Mobile number updated successfully.

findContactIndex()
                 :->Finds contact index using name, mobile number, or email ID.
                  ->Returns -1 if contact is not found.

isNameUniqueWhileEditing()
                 :->Checks whether new name belongs to another contact.

isMobileUniqueWhileEditing()
                 :->Checks whether new mobile number belongs to another contact.

isEmailUniqueWhileEditing()
                 :->Checks whether new email belongs to another contact.


*/
#include <stdio.h>
#include <string.h>
#include "contact.h"

// Finds a contact index using name, mobile number, or email.
static int findContactIndex(struct Addressbook *addressbook,
                            int choice,
                            char *value)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (choice == 1 &&
            strcmp(addressbook->contact[i].name, value) == 0)
        {
            return i;
        }

        if (choice == 2 &&
            strcmp(addressbook->contact[i].mobile, value) == 0)
        {
            return i;
        }

        if (choice == 3 &&
            strcmp(addressbook->contact[i].email, value) == 0)
        {
            return i;
        }
    }

    return -1;
}

// Checks whether the name belongs to another contact.
static int isNameUniqueWhileEditing(struct Addressbook *addressbook,
                                    char *name,
                                    int currentIndex)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (i != currentIndex &&
            strcmp(addressbook->contact[i].name, name) == 0)
        {
            return 0;
        }
    }

    return 1;
}

// Checks whether the mobile number belongs to another contact.
static int isMobileUniqueWhileEditing(struct Addressbook *addressbook,
                                      char *mobile,
                                      int currentIndex)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (i != currentIndex &&
            strcmp(addressbook->contact[i].mobile, mobile) == 0)
        {
            return 0;
        }
    }

    return 1;
}

// Checks whether the email belongs to another contact.
static int isEmailUniqueWhileEditing(struct Addressbook *addressbook,
                                     char *email,
                                     int currentIndex)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (i != currentIndex &&
            strcmp(addressbook->contact[i].email, email) == 0)
        {
            return 0;
        }
    }

    return 1;
}

// Directly edits name, mobile number, or email.
void editContact(struct Addressbook *addressbook)
{
    int choice;
    int index;
    char oldValue[50];

    if (addressbook->count == 0)
    {
        printf("Addressbook is empty.\n");
        return;
    }

    do
    {
        printf("\nEdit Menu\n");
        printf("1. Edit name\n");
        printf("2. Edit mobile number\n");
        printf("3. Edit email\n");
        printf("4. Exit edit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Enter a number from 1 to 4.\n");

            while (getchar() != '\n')
            {
            }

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
            printf("Enter current name: ");
        }
        else if (choice == 2)
        {
            printf("Enter current mobile number: ");
        }
        else
        {
            printf("Enter current email: ");
        }

        scanf(" %49[^\n]", oldValue);

        index = findContactIndex(addressbook, choice, oldValue);

        if (index == -1)
        {
            printf("Contact not found!\n");
            continue;
        }

        if (choice == 1)
        {
            do
            {
                printf("Enter new name: ");
                scanf(" %49[^\n]", addressbook->contact[index].name);

                if (!isValid_name(addressbook->contact[index].name))
                {
                    continue;
                }

                if (!isNameUniqueWhileEditing(
                        addressbook,
                        addressbook->contact[index].name,
                        index))
                {
                    printf("Error: Name already exists.\n");
                    continue;
                }

                break;

            } while (1);

            printf("Name updated successfully.\n");
        }
        else if (choice == 2)
        {
            do
            {
                int validMobile;

                printf("Enter new mobile number: ");
                scanf(" %19[^\n]", addressbook->contact[index].mobile);

                validMobile = isValid_mobile(
                    addressbook->contact[index].mobile);

                if (validMobile &&
                    !isMobileUniqueWhileEditing(
                        addressbook,
                        addressbook->contact[index].mobile,
                        index))
                {
                    printf("Error: Mobile number already exists.\n");
                    validMobile = 0;
                }

                if (validMobile)
                {
                    break;
                }

            } while (1);

            printf("Mobile number updated successfully.\n");
        }
        else
        {
            do
            {
                int validEmail;

                printf("Enter new email: ");
                scanf(" %49[^\n]", addressbook->contact[index].email);

                validEmail = isValid_mail(
                    addressbook->contact[index].email);

                if (validEmail &&
                    !isEmailUniqueWhileEditing(
                        addressbook,
                        addressbook->contact[index].email,
                        index))
                {
                    printf("Error: Email already exists.\n");
                    validEmail = 0;
                }

                if (validEmail)
                {
                    break;
                }

            } while (1);

            printf("Email updated successfully.\n");
        }

    } while (1);
}