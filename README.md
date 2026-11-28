# 📒 Address Book Management System in C

## 📌 Project Overview

The **Address Book Management System** is a console-based application developed using the C programming language. It helps users manage contact information efficiently by allowing them to create, search, edit, delete, display, save, and load contacts.

The project uses structures, pointers, file handling, and modular programming concepts in C.

## ✨ Features

- **Create Contact:** Add a new contact with name, mobile number, and email address.
- **Search Contact:** Search for a contact using available details.
- **Edit Contact:** Modify existing contact information.
- **Delete Contact:** Remove a contact from the address book.
- **Display Contacts:** View all saved contacts.
- **Save Contacts:** Store contact details in a CSV file.
- **Load Contacts:** Retrieve previously saved contacts when the application starts.
- **Input Validation:** Validate names, mobile numbers, and email addresses.
- **Duplicate Validation:** Prevent duplicate mobile numbers and email addresses.

## 🛠️ Technologies Used

- Programming Language: C
- Compiler: GCC
- Concepts:
  - Structures
  - Pointers
  - Functions
  - File Handling
  - Dynamic Memory Allocation
  - Modular Programming
  - String Handling

## 📂 Project Structure

```text
AddressBook/
│
├── main.c
├── contact.h
├── createcontact.c
├── searchcontact.c
├── editcontact.c
├── deletecontact.c
├── displayallcontacts.c
├── savecontact.c
├── loadcontact.c
├── validate.c
├── contact.csv
└── documentation.txt
```

## ⚙️ How to Compile

Make sure GCC is installed on your system.

Open the terminal in the project directory and execute:

```bash
gcc main.c createcontact.c searchcontact.c editcontact.c deletecontact.c displayallcontacts.c savecontact.c loadcontact.c validate.c -o addressbook
```

## ▶️ How to Run

**For Linux / Ubuntu / WSL:**

```bash
./addressbook
```

**For Windows:**

```bash
addressbook.exe
```

## 💻 Application Operations

After running the program, users can select the required operation from the menu:

1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. Display All Contacts
6. Save Contacts
7. Exit

*Note: Menu options may vary depending on the implementation.*

## 📁 Data Storage

Contact information is stored in a CSV file (`contact.csv`) using file handling concepts.

This allows contact details to be saved and retrieved for future use.

## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

- Developing real-time console-based applications using C.
- Understanding structures and pointers.
- Implementing file operations.
- Managing data using dynamic memory allocation.
- Developing modular programs using multiple source files.
- Applying input validation techniques.
- Improving problem-solving and debugging skills.

## 👨‍💻 Author

**Gundluru Poorna Sai**
---

⭐ If you find this project useful, feel free to star the repository!
