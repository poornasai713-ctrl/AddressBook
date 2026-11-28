/*------------------------------------------------------------
2. contact.h
------------------------------------------------------------

struct contact   :->Stores details of one contact.
                  ->name stores contact name.
                  ->mobile stores contact mobile number.
                  ->email stores contact email ID.

struct Addressbook
                 :->Stores all contacts in an array.
                  ->Maximum 100 contacts can be stored.
                  ->count stores current number of contacts.

Function Declarations
                 :->Contains declarations for all project functions.

*/
#ifndef CONTACT_H
#define CONTACT_H

// Structure to store contact details
struct contact
{
    char name[50];
    char mobile[20];
    char email[50];
};

// Structure to store all contacts
struct Addressbook
{
    struct contact contact[100];
    int count;
};

// Function to create a new contact
void createContact(struct Addressbook *addressbook);

// Function to search a contact
void searchContact(struct Addressbook *addressbook);

// Function to edit a contact
void editContact(struct Addressbook *addressbook);

// Function to delete a contact
void deleteContact(struct Addressbook *addressbook);

// Function to display all contacts
void displayallContacts(struct Addressbook *addressbook);

// Function to save contacts
void savecontact(struct Addressbook *addressbook);

// Function to load contacts
void loadcontact(struct Addressbook *addressbook);

// Function to search a contact by name
void search_name(struct Addressbook *addressbook);

// Function to search a contact by mobile number
void search_mobile(struct Addressbook *addressbook);

// Function to search a contact by email
void search_email(struct Addressbook *addressbook);

// Function to validate a mobile number
int isValid_mobile(char *mobile);

// Function to validate a name
int isValid_name(char *name);

// Function to check whether a name is unique
int isName_unique(struct Addressbook *addressbook, char *name);

// Function to validate an email address
int isValid_mail(char *email);

// Function to check whether a mobile number is unique
int isMobile_unique(struct Addressbook *addressbook, char *mobile);

// Function to check whether an email address is unique
int is_emailUnique(struct Addressbook *addressbook, char *email);

#endif