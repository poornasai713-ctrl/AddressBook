/*------------------------------------------------------------
3. createcontact.c
------------------------------------------------------------

createContact()  :->Creates a new contact.
                  ->Checks whether address book has reached 100 contacts.
                  ->Reads name, mobile number, and email ID.
                  ->Validates every entered detail.
                  ->Does not allow duplicate name.
                  ->Does not allow duplicate mobile number.
                  ->Does not allow duplicate email ID.
                  ->Increases contact count after successful creation.
                  ->Asks user: Create another contact? (yes/no)

                  ->If user enters yes:
                    Program asks details for another contact.

                  ->If user enters no:
                    Contact creation stops.
                    Program returns to Main Menu.

Example          :->Enter your name: Poorna Sai
                  ->Enter your mobile number: 9632587410
                  ->Enter your email: poornasai@gmail.com
                  ->Contact created successfully.
                  ->Create another contact? (yes/no): no
                  ->Program returns to Main Menu.
*/
#include <stdio.h>
#include <string.h>
#include "contact.h"

// Creates contacts and asks whether another contact is required.
void createContact(struct Addressbook *addressbook)
{
    char answer[10];

    do
    {
        if (addressbook->count >= 100)
        {
            printf("Addressbook is full.\n");
            return;
        }

        // Reads a valid and unique name.
        do
        {
            printf("Enter your name: ");
            scanf(" %49[^\n]",
                  addressbook->contact[addressbook->count].name);

            if (!isValid_name(
                    addressbook->contact[addressbook->count].name))
            {
                continue;
            }

            if (!isName_unique(
                    addressbook,
                    addressbook->contact[addressbook->count].name))
            {
                printf("Error: Name already exists. Enter another name.\n");
                continue;
            }

            break;

        } while (1);

        // Reads a valid and unique mobile number.
        do
        {
            int validMobile;

            printf("Enter your mobile number: ");
            scanf(" %19[^\n]",
                  addressbook->contact[addressbook->count].mobile);

            validMobile = isValid_mobile(
                addressbook->contact[addressbook->count].mobile);

            if (validMobile &&
                !isMobile_unique(
                    addressbook,
                    addressbook->contact[addressbook->count].mobile))
            {
                printf("Error: Mobile number already exists.\n");
                validMobile = 0;
            }

            if (validMobile)
            {
                break;
            }

        } while (1);

        // Reads a valid and unique email ID.
        do
        {
            int validEmail;

            printf("Enter your email: ");
            scanf(" %49[^\n]",
                  addressbook->contact[addressbook->count].email);

            validEmail = isValid_mail(
                addressbook->contact[addressbook->count].email);

            if (validEmail &&
                !is_emailUnique(
                    addressbook,
                    addressbook->contact[addressbook->count].email))
            {
                printf("Error: Email ID already exists.\n");
                validEmail = 0;
            }

            if (validEmail)
            {
                break;
            }

        } while (1);

        addressbook->count++;

        printf("Contact created successfully.\n");

        // Asks whether the user wants to create one more contact.
        do
        {
            printf("Create another contact? (yes/no): ");
            scanf(" %9s", answer);

            if (strcmp(answer, "yes") != 0 &&
                strcmp(answer, "no") != 0)
            {
                printf("Error: Please enter yes or no.\n");
            }

        } while (strcmp(answer, "yes") != 0 &&
                 strcmp(answer, "no") != 0);

    } while (strcmp(answer, "yes") == 0);
}