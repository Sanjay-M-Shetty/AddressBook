#ifndef ADDRESSBOOK_H
#define ADDRESSBOOK_H

#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 100

struct Contact
{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook
{
    struct Contact contacts[MAX_CONTACTS];
    int contactCount;

    /* Stores actual indexes of search results */
    int index_record[MAX_CONTACTS];
    int ir_size;
};

/* Main operations */
void add_contact(struct AddressBook *addressBook);
void search_contact(struct AddressBook *addressBook);
void edit_contact(struct AddressBook *addressBook);
void delete_contact(struct AddressBook *addressBook);
void list_contacts(struct AddressBook *addressBook);

/* File operations */
void saveContacts(struct AddressBook *addressBook);
void loadContacts(struct AddressBook *addressBook);

/* Validation */
int validate_mobile(char *phone_num, struct Contact *contacts, int phone_count);
int validate_email(char *email_id, struct Contact *contacts, int email_count);

/* Search operations */
void search_name(struct AddressBook *addressBook, char searchname[]);
void search_phone(struct AddressBook *addressBook, char searchphone[]);
void search_email(struct AddressBook *addressBook, char searchemail[]);

#endif