/*------------------------------------------------------------
10. validate.c
------------------------------------------------------------

isValid_name()   :->Checks whether name has at least 4 characters.
                  ->Allows only alphabets and spaces.
                  ->Does not allow digits or special characters.

isValid_mobile() :->Checks whether mobile number has exactly 10 digits.
                  ->Allows only digits.
                  ->Checks whether first digit is between 6 and 9.

isValid_mail()   :->Checks whether email contains one @ symbol.
                  ->Checks whether dot exists after @ symbol.
                  ->Checks whether email ends with .com.
                  ->Allows lowercase letters and digits.
                  ->Does not allow spaces or invalid special characters.

isName_unique()  :->Checks whether name already exists.
                  ->Returns false if duplicate name is found.

isMobile_unique():->Checks whether mobile number already exists.
                  ->Returns false if duplicate mobile number is found.

is_emailUnique() :->Checks whether email ID already exists.
                  ->Returns false if duplicate email ID is found.

*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "contact.h"

// Validates a 10 digit mobile number.
int isValid_mobile(char *mobile)
{
    size_t length = strlen(mobile);

    for (size_t i = 0; i < length; i++)
    {
        if (!isdigit((unsigned char)mobile[i]))
        {
            printf("Error: Only digits are allowed in phone number.\n");
            return 0;
        }
    }

    if (length != 10)
    {
        printf("Error: Phone number must contain exactly 10 digits.\n");
        return 0;
    }

    if (mobile[0] < '6' || mobile[0] > '9')
    {
        printf("Error: First digit must be between 6 and 9.\n");
        return 0;
    }

    return 1;
}

// Validates a name with at least four letters.
int isValid_name(char *name)
{
    size_t length = strlen(name);

    if (length < 4)
    {
        printf("Error: Name must contain at least 4 characters.\n");
        return 0;
    }

    for (size_t i = 0; i < length; i++)
    {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
        {
            printf("Error: Name should contain only alphabets and spaces.\n");
            return 0;
        }
    }

    return 1;
}

// Validates an email address in name@domain.com format.
int isValid_mail(char *email)
{
    char *at = strchr(email, '@');
    char *dot;

    if (at == NULL)
    {
        printf("Error: Missing @.\n");
        return 0;
    }

    if (strchr(at + 1, '@') != NULL)
    {
        printf("Error: Only one @ is allowed.\n");
        return 0;
    }

    dot = strchr(at + 1, '.');

    if (dot == NULL)
    {
        printf("Error: Missing dot after @.\n");
        return 0;
    }

    if (strchr(dot + 1, '.') != NULL)
    {
        printf("Error: Only one dot is allowed.\n");
        return 0;
    }

    if (at == email || dot == at + 1)
    {
        printf("Error: Characters are required before @ and between @ and dot.\n");
        return 0;
    }

    if (strcmp(dot, ".com") != 0)
    {
        printf("Error: Email must end with .com.\n");
        return 0;
    }

    for (char *p = email; p < dot; p++)
    {
        if (p != at &&
            !(*p >= 'a' && *p <= 'z') &&
            !isdigit((unsigned char)*p))
        {
            printf("Error: Email may contain only lowercase letters and digits.\n");
            return 0;
        }
    }

    return 1;
}

// Checks whether the name is unique.
int isName_unique(struct Addressbook *addressbook, char *name)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (strcmp(addressbook->contact[i].name, name) == 0)
        {
            return 0;
        }
    }

    return 1;
}

// Checks whether the mobile number is unique.
int isMobile_unique(struct Addressbook *addressbook, char *mobile)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (strcmp(addressbook->contact[i].mobile, mobile) == 0)
        {
            return 0;
        }
    }

    return 1;
}

// Checks whether the email is unique.
int is_emailUnique(struct Addressbook *addressbook, char *email)
{
    for (int i = 0; i < addressbook->count; i++)
    {
        if (strcmp(addressbook->contact[i].email, email) == 0)
        {
            return 0;
        }
    }

    return 1;
}