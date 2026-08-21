#include "addressbook.h"

int main()
{
    int choice;

    struct AddressBook addressBook;

    addressBook.contactCount = 0;
    addressBook.ir_size = 0;

    /* Load existing contacts */
    loadContacts(&addressBook);

    do
    {
        printf("\n===============================\n");
        printf("        ADDRESS BOOK\n");
        printf("===============================\n");
        printf("1. Add/Create Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List All Contacts\n");
        printf("6. Save Contacts\n");
        printf("7. Exit\n");
        printf("===============================\n");

        printf("Enter your choice: ");

        /* Check whether input is an integer */
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number from 1 to 7.\n");

            /* Clear invalid characters */
            while (getchar() != '\n');

            continue;
        }

        switch (choice)
        {
            case 1:
                add_contact(&addressBook);
                break;

            case 2:
                search_contact(&addressBook);
                break;

            case 3:
                edit_contact(&addressBook);
                break;

            case 4:
                delete_contact(&addressBook);
                break;

            case 5:
                list_contacts(&addressBook);
                break;

            case 6:
                saveContacts(&addressBook);
                break;

            case 7:
                printf("Exiting Address Book...\n");
                break;

            default:
                printf("Invalid choice. Please enter a number from 1 to 7.\n");
        }

    } while (choice != 7);

    return 0;
}