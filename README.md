# Address Book Application in C

📌 Project Overview 
The "Address Book Application" is a command-line program developed in C to store, search, edit, and manage contact details efficiently. It uses structured data management, modular code design, and file handling to maintain persistent storage across sessions.


🎯 Features
* "Create Contacts": Add new entries with name, phone number, and email address. Includes input validation to prevent invalid or duplicate phone numbers and emails.
* "List Contacts": Display all saved contacts in a structured format.
* "Search Contacts": Search for contacts by name, mobile number, or email address.
* "Edit Contacts": Modify specific details (name, phone, email) for existing contacts.
* "Delete Contacts": Remove unwanted contacts and dynamically adjust the list.
* "Persistent Storage": Automatically load contacts from file on startup and save modifications back to disk.


📁 Project Structure

AddressBook/
│
├── main.c
├── addressbook.c
├── addressbook.h
├── database.csv
└── README.md


🛠️ Technical Highlights & Learning Outcomes

* Structures & Memory: Utilizes C `struct` types to organize contact attributes efficiently.
* Input Validation: Enforces strict regex/pattern checking for 10-digit mobile numbers and standardized email formats.
* File Handling: Implements `FILE` I/O operations to read and write contact databases for data persistence.
* Modular Codebase: Separates declarations, driver logic, and helper functions across dedicated source and header files.
