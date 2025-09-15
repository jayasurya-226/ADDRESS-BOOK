#include <stdio.h>       // For standard input/ output functions
#include "contact.h"     // Header file for contact management functions and structures
#include <stdlib.h>      // For system() and other utility functions
#include "color.h"       // Header for color definitions (using for style text)
// Function to clear the console screen 
void clearScreen() {
#ifdef _WIN32
    system("cls");   // Clear screen on Windows
#else
    system("clear"); // Clear screen on Linux/Ubuntu
#endif
}

/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    int option;  // variable store menu choice
    struct Address_book addressbook;  // structure to hold all contacts
    addressbook.contact_count = 0;   // intilize contact count to 0

    // init_intitalization(&addressbook);
    // Load previously saved contacts before showing menu
    loading_effect("Loading contacts", 5);
    load_contacts(&addressbook); // load contacts from file

// Main menu loop (runs until user chooses Exit option)
     while (1)
    {
        clearScreen(); // clearing screen before printing the main menu

        // Colored menu
        printf("\033[1;34m=====================================\033[0m\n");
        printf("\033[1;32m       ADDRESS BOOK MAIN MENU       \033[0m\n");
        printf("\033[1;34m=====================================\033[0m\n");

        printf("\033[33m1. Add Contact\033[0m\n");
        printf("\033[33m2. Delete Contact\033[0m\n");
        printf("\033[33m3. Edit Contact\033[0m\n");
        printf("\033[33m4. Search Contact\033[0m\n");
        printf("\033[33m5. Display All Contacts\033[0m\n");
        printf("\033[33m6. Save Contacts\033[0m\n");
        printf("\033[33m7. Exit\033[0m\n");

        printf("\033[1;34m=====================================\033[0m\n");
        printf("Enter your option: ");
        //getchar();

        scanf("%d", &option); // reading the user's choice

        // Handle user choice using switch case
        switch (option)
        {
            case 1:
                printf("\033[1;36m\n>>> Add Contact <<<\033[0m\n");   // display section tittle
                create_contact(&addressbook);                         // call function to create  contact
                break;

            case 2:
                printf("\033[1;36m\n>>> Delete Contact Menu <<<\033[0m\n");   // display section title
                delete_contact(&addressbook);
                                                                              // call function to delete contact
                break;

            case 3:
                printf("\033[1;36m\n>>> Edit Contact Menu <<<\033[0m\n");    // display section title
                edit_contact(&addressbook); 
                                              // call function to edit contact
                break;

            case 4:
                printf("\033[1;36m\n>>> Search Contact Menu <<<\033[0m\n");  // display section title
                search_contacts(&addressbook);                               // call function to search contact
                break;

            case 5:
                printf("\033[1;36m\n>>> Contact List <<<\033[0m\n");       // display section tittle
                list_contacts(&addressbook);                               // call function to contact list
                break;

            case 6:
                loading_effect("Saving contacts", 5);                        // display section tittle
                save_contacts(&addressbook);                                // call function to save contacts
                break;

            case 7:
                loading_effect("Saving contacts", 5);             // display saving contacts effect
                save_contacts(&addressbook);                      // call function to save contacts
                printf("\033[1;33m\nINFO: Exiting...\033[0m\n");
                return 0;

            default:
                printf("\033[31mInvalid option! Please try again.\033[0m\n");   // invalid option
                break;
        }
    }

    return 0;     // exit programm
}
