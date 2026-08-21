#include "addressbook.h"
#include <ctype.h>

/* =========================================================
   MOBILE NUMBER VALIDATION
   ========================================================= */

int validate_mobile(char *phone_num,
                    struct Contact *contacts,
                    int phone_count)
{
    int length = strlen(phone_num);

    /* Mobile number must contain exactly 10 digits */
    if (length != 10)
    {
        printf("Invalid mobile number. Enter 10 digits.\n");
        return 1;
    }

    /* First digit must be 6, 7, 8 or 9 */
    if (phone_num[0] < '6' || phone_num[0] > '9')
    {
        printf("Invalid mobile number. First digit must be 6-9.\n");
        return 1;
    }

    /* Check every character is a digit */
    for (int i = 0; i < length; i++)
    {
        if (!isdigit((unsigned char)phone_num[i]))
        {
            printf("Invalid mobile number. Only digits are allowed.\n");
            return 1;
        }
    }

    /* Check duplicate mobile number */
    for (int i = 0; i < phone_count; i++)
    {
        if (strcmp(phone_num, contacts[i].phone) == 0)
        {
            printf("Mobile number already exists.\n");
            return 1;
        }
    }

    return 0;
}


/* =========================================================
   EMAIL VALIDATION
   ========================================================= */

int validate_email(char *email_id,
                   struct Contact *contacts,
                   int email_count)
{
    int length = strlen(email_id);

    /* Basic length check */
    if (length == 0 || length >= 50)
    {
        printf("Invalid email.\n");
        return 1;
    }

    /* Check for spaces */
    for (int i = 0; i < length; i++)
    {
        if (isspace((unsigned char)email_id[i]))
        {
            printf("Email must not contain spaces.\n");
            return 1;
        }
    }

    /* Email must contain @gmail.com */
    char *at = strchr(email_id, '@');

    if (at == NULL)
    {
        printf("Invalid email. '@' is missing.\n");
        return 1;
    }

    /* Only one @ is allowed */
    if (strchr(at + 1, '@') != NULL)
    {
        printf("Invalid email. Multiple '@' symbols found.\n");
        return 1;
    }

    /* @ cannot be the first character */
    if (at == email_id)
    {
        printf("Invalid email.\n");
        return 1;
    }

    /* Check for gmail.com */
    if (strcmp(at, "@gmail.com") != 0)
    {
        printf("Email must end with @gmail.com.\n");
        return 1;
    }

    /* Check duplicate email */
    for (int i = 0; i < email_count; i++)
    {
        if (strcmp(email_id, contacts[i].email) == 0)
        {
            printf("Email already exists.\n");
            return 1;
        }
    }

    return 0;
}


/* =========================================================
   SEARCH BY NAME
   ========================================================= */

void search_name(struct AddressBook *addressBook, char searchname[])
{
    int found = 0;
    int display_index = 1;

    addressBook->ir_size = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strstr(addressBook->contacts[i].name, searchname) != NULL)
        {
            printf("%d. %s | %s | %s\n",
                   display_index,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            addressBook->index_record[addressBook->ir_size] = i;

            addressBook->ir_size++;
            display_index++;
            found = 1;
        }
    }

    if (!found)
    {
        printf("No contact found with that name.\n");
    }
}


/* =========================================================
   SEARCH BY PHONE
   ========================================================= */

void search_phone(struct AddressBook *addressBook, char searchphone[])
{
    int found = 0;
    int display_index = 1;

    addressBook->ir_size = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strstr(addressBook->contacts[i].phone, searchphone) != NULL)
        {
            printf("%d. %s | %s | %s\n",
                   display_index,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            addressBook->index_record[addressBook->ir_size] = i;

            addressBook->ir_size++;
            display_index++;
            found = 1;
        }
    }

    if (!found)
    {
        printf("No contact found with that phone number.\n");
    }
}


/* =========================================================
   SEARCH BY EMAIL
   ========================================================= */

void search_email(struct AddressBook *addressBook, char searchemail[])
{
    int found = 0;
    int display_index = 1;

    addressBook->ir_size = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strstr(addressBook->contacts[i].email, searchemail) != NULL)
        {
            printf("%d. %s | %s | %s\n",
                   display_index,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            addressBook->index_record[addressBook->ir_size] = i;

            addressBook->ir_size++;
            display_index++;
            found = 1;
        }
    }

    if (!found)
    {
        printf("No contact found with that email.\n");
    }
}


/* =========================================================
   ADD CONTACT
   ========================================================= */

void add_contact(struct AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full.\n");
        return;
    }

    struct Contact *contact =
        &addressBook->contacts[addressBook->contactCount];

    printf("\nEnter name: ");
    scanf(" %49[^\n]", contact->name);

    /* Validate mobile */
    do
    {
        printf("Enter mobile number: ");
        scanf("%14s", contact->phone);

    } while (validate_mobile(contact->phone,
                             addressBook->contacts,
                             addressBook->contactCount) != 0);


    /* Validate email */
    do
    {
        printf("Enter email: ");
        scanf("%49s", contact->email);

    } while (validate_email(contact->email,
                            addressBook->contacts,
                            addressBook->contactCount) != 0);

    addressBook->contactCount++;

    printf("Contact added successfully.\n");
}


/* =========================================================
   SEARCH CONTACT MENU
   ========================================================= */

void search_contact(struct AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("Address book is empty.\n");
        return;
    }

    int search_choice;

    printf("\nSearch Contact\n");
    printf("-------------------------\n");
    printf("1. Search by Name\n");
    printf("2. Search by Mobile Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &search_choice);

    char searchname[50];
    char searchphone[15];
    char searchemail[50];

    switch (search_choice)
    {
        case 1:
            printf("Enter name: ");
            scanf(" %49[^\n]", searchname);

            search_name(addressBook, searchname);
            break;

        case 2:
            printf("Enter mobile number: ");
            scanf("%14s", searchphone);

            search_phone(addressBook, searchphone);
            break;

        case 3:
            printf("Enter email: ");
            scanf("%49s", searchemail);

            search_email(addressBook, searchemail);
            break;

        default:
            printf("Invalid search choice.\n");
    }
}


/* =========================================================
   EDIT CONTACT
   ========================================================= */

void edit_contact(struct AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("Address book is empty.\n");
        return;
    }

    int search_choice;

    printf("\nSearch contact to edit\n");
    printf("1. Search by Name\n");
    printf("2. Search by Mobile Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &search_choice);

    char searchname[50];
    char searchphone[15];
    char searchemail[50];

    switch (search_choice)
    {
        case 1:
            printf("Enter name: ");
            scanf(" %49[^\n]", searchname);
            search_name(addressBook, searchname);
            break;

        case 2:
            printf("Enter mobile number: ");
            scanf("%14s", searchphone);
            search_phone(addressBook, searchphone);
            break;

        case 3:
            printf("Enter email: ");
            scanf("%49s", searchemail);
            search_email(addressBook, searchemail);
            break;

        default:
            printf("Invalid search choice.\n");
            return;
    }

    if (addressBook->ir_size == 0)
    {
        return;
    }

    int select_index;

    printf("\nSelect contact number to edit: ");
    scanf("%d", &select_index);

    if (select_index < 1 ||
        select_index > addressBook->ir_size)
    {
        printf("Invalid selection.\n");
        return;
    }

    int actual_index =
        addressBook->index_record[select_index - 1];

    int edit_choice;

    printf("\nEdit Contact\n");
    printf("1. Edit Name\n");
    printf("2. Edit Phone\n");
    printf("3. Edit Email\n");

    printf("Enter your choice: ");
    scanf("%d", &edit_choice);

    switch (edit_choice)
    {
        case 1:
            printf("Enter new name: ");
            scanf(" %49[^\n]",
                  addressBook->contacts[actual_index].name);

            printf("Name updated successfully.\n");
            break;

        case 2:
        {
            char new_phone[15];

            do
            {
                printf("Enter new phone number: ");
                scanf("%14s", new_phone);

            } while (validate_mobile(new_phone,
                                     addressBook->contacts,
                                     addressBook->contactCount) != 0);

            strcpy(addressBook->contacts[actual_index].phone,
                   new_phone);

            printf("Phone number updated successfully.\n");
            break;
        }

        case 3:
        {
            char new_email[50];

            do
            {
                printf("Enter new email: ");
                scanf("%49s", new_email);

            } while (validate_email(new_email,
                                     addressBook->contacts,
                                     addressBook->contactCount) != 0);

            strcpy(addressBook->contacts[actual_index].email,
                   new_email);

            printf("Email updated successfully.\n");
            break;
        }

        default:
            printf("Invalid edit choice.\n");
    }
}


/* =========================================================
   DELETE CONTACT
   ========================================================= */

void delete_contact(struct AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("Address book is empty.\n");
        return;
    }

    int search_choice;

    printf("\nSearch contact to delete\n");
    printf("1. Search by Name\n");
    printf("2. Search by Mobile Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &search_choice);

    char searchname[50];
    char searchphone[15];
    char searchemail[50];

    switch (search_choice)
    {
        case 1:
            printf("Enter name: ");
            scanf(" %49[^\n]", searchname);
            search_name(addressBook, searchname);
            break;

        case 2:
            printf("Enter mobile number: ");
            scanf("%14s", searchphone);
            search_phone(addressBook, searchphone);
            break;

        case 3:
            printf("Enter email: ");
            scanf("%49s", searchemail);
            search_email(addressBook, searchemail);
            break;

        default:
            printf("Invalid search choice.\n");
            return;
    }

    if (addressBook->ir_size == 0)
    {
        return;
    }

    int delete_index;

    printf("\nSelect contact number to delete: ");
    scanf("%d", &delete_index);

    /* IMPORTANT: <= instead of < */
    if (delete_index < 1 ||
        delete_index > addressBook->ir_size)
    {
        printf("Invalid selection.\n");
        return;
    }

    int actual_delete_index =
        addressBook->index_record[delete_index - 1];

    /* Shift remaining contacts */
    for (int i = actual_delete_index;
         i < addressBook->contactCount - 1;
         i++)
    {
        addressBook->contacts[i] =
            addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
}


/* =========================================================
   LIST CONTACTS
   ========================================================= */

void list_contacts(struct AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("\nAddress book is currently empty.\n");
        return;
    }

    printf("\n====================================================\n");
    printf("                  CONTACT LIST\n");
    printf("====================================================\n");

    printf("%-5s %-25s %-15s %-30s\n",
           "No.",
           "Name",
           "Phone",
           "Email");

    printf("----------------------------------------------------\n");

    for (int i = 0;
         i < addressBook->contactCount;
         i++)
    {
        printf("%-5d %-25s %-15s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("----------------------------------------------------\n");
    printf("Total contacts: %d\n",
           addressBook->contactCount);
}


/* =========================================================
   SAVE CONTACTS
   ========================================================= */

void saveContacts(struct AddressBook *addressBook)
{
    FILE *fp = fopen("database.csv", "w");

    if (fp == NULL)
    {
        perror("Unable to open database.csv");
        return;
    }

    for (int i = 0;
         i < addressBook->contactCount;
         i++)
    {
        fprintf(fp,
                "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully.\n");
}


/* =========================================================
   LOAD CONTACTS
   ========================================================= */

void loadContacts(struct AddressBook *addressBook)
{
    FILE *fp = fopen("database.csv", "r");

    if (fp == NULL)
    {
        /* File may not exist during first execution */
        return;
    }

    while (addressBook->contactCount < MAX_CONTACTS &&
           fscanf(fp,
                  " %49[^,],%14[^,],%49[^\n]",
                  addressBook->contacts[
                      addressBook->contactCount].name,
                  addressBook->contacts[
                      addressBook->contactCount].phone,
                  addressBook->contacts[
                      addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
    }

    fclose(fp);

    printf("%d contacts loaded successfully.\n",
           addressBook->contactCount);
}