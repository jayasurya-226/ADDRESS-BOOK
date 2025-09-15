#include <stdio.h>
#include "contact.h"
#include "color.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif


/* Function definitions */
// void init_intitalization(struct Address_book *addressbook)
// {
// }
// ================= Loading effect function =================
void loading_effect(const char *message, int dots)
{
   // main message in green
    printf(COLOR_GREEN "%s" COLOR_RESET, message);
    fflush(stdout); // flush buffer to display

    // printing dots one by one 
    for (int i = 0; i < dots; i++)
    {
        printf(COLOR_YELLOW "." COLOR_RESET);
        fflush(stdout);
        // display for animation
        #ifdef _WIN32
        Sleep(500);  // windows
        #else
        usleep(500000);  // linux
        #endif
    }
    printf("\n"); // end with new line after dots
}
// ------------------------------------------------------------------
// =========== sort contacts by name ===============================================
void sort_contacts_by_name(struct Address_book *addressbook) {

   int n = addressbook->contact_count;   // geting total no of contacts
// sort by name using simple bubble sort technique

   // outer loop for each contact
    for (int i = 0; i < n - 1; i++)
    {
        // inner loop to compare current contact
        for (int j = i + 1; j < n; j++)
        {
            // comparename of two contacts
            if (strcmp(addressbook->contact_details[i].Name,
                       addressbook->contact_details[j].Name) > 0)
            {
                // Swap contacts
                struct Contact_data temp = addressbook->contact_details[i];
                addressbook->contact_details[i] = addressbook->contact_details[j];
                addressbook->contact_details[j] = temp;
            }
        }
    }
}
//------------------------------------------------------------------------------------------------
// ============  name validation ============================================
void valid_name(char *name) //fun to validate name
{
    int repeat =1; // repeat varible to controlling validation loop
    while(repeat)
    {
        repeat =0; // assume valid input is 0

        scanf(" %[^\n]",name); // using selective for spaces
        // cheking if first character is space
        if(name[0]==' ')
        {
            printf("First letter must be Aplphabets.try again !\n");
            repeat = 1; // repeat input
            continue;   // skip to next iteration
        }
        // loop through each charcter is the name
        for(int i = 0; name[i] != '\0'; i++)
        {
            //  if char not alph and space 
            if(!isalpha(name[i]) && name[i] != ' ')
            {
                printf("Name should only alphabets.try again!\n");
                repeat=1;  // repeat input
                break; // exit for loop
            }
        }
    }
    printf("The name is valid\n"); // succesufull valid
}
// ===================================================================================
// ====================== MOBILE VALIDATION ==================================
void valid_mob(char *mobile_number,struct Address_book *addressbook)
// function to validate mobile number
{

   int dup = 1; // flag for dup check
    do
    {
        dup = 0; // asuume no dup initially
        int repeat = 1; // flag for validation format
        do
        {
            repeat = 0; // asume valid input
            scanf(" %s", mobile_number); // reading mobile numbers as string

            //  Check length
            if (strlen(mobile_number) != 10)
            {
                printf("Mobile number must be 10 digits! Try again\n");
                repeat = 1;
                continue;
            }

            //  Check all digits
            for (int i = 0; mobile_number[i] != '\0'; i++)
            {
                if (!isdigit(mobile_number[i]))
                {
                    printf("Mobile number should contain only digits. Try again!\n");
                    repeat = 1;
                    break;
                }
            }

            if (repeat)
                continue; // restart loop if invalid

            //  Check starting digit (must be 6, 7, 8, or 9)
            if (mobile_number[0] != '6' && mobile_number[0] != '7' && mobile_number[0] != '8' && mobile_number[0] != '9')
            {
                printf("Mobile number must start with 6, 7, 8, or 9! Try again\n");
                repeat = 1;
            }

        } while (repeat); // repeat untill valid format

        //  Check for duplicates in the address book
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mobile_number, mobile_number) == 0)
            {
                printf("Mobile number already exists. Give another one\n");
                dup = 1; // duplicate found 
                break;  // exit loop
            }
        }
        if (!dup) // no dup mob num is valid
        {
            printf("The mobile number is valid\n");
        }
    } while (dup); // repeat untill no duplicates
}
// ------------------------------------------------------------------
// ================ MAIL ID VALIDATION ======================================
void valid_mail_id(char *mail_id,struct Address_book *addressbook)
// function to validate mail id
{
    int dup=1;
    do{
        dup=0;
    int repeat =1;
    do
    {
       repeat=0;
       scanf(" %s",mail_id);
       // count '@' and find its position
       int at_count=0;
       int at_pos=0;
       for(int i=0; mail_id[i] != '\0'; i++)
       {
        if(mail_id[i]=='@')
        {
            at_count++;
            at_pos =i;
        }
       }
       // check if only one '@' exists
       if(at_count!=1)
       {
        printf("The mail should contain only one @. try again\n");
        repeat=1;
        continue;
       }
       // check minimum 5 characters before '@'
     if(at_pos<5)
       {
        printf("Before @. it contain must be 5 characters.\n");
        repeat=1;
        continue;
       }
       // check if first character is lowercase
       if(!islower(mail_id[0]))
       {
        printf("First character is must be lower case.\n");
        repeat=1;
        continue;
       }
       // validate character before '@'
       int n=0;
       for(int i=0;i < at_pos; i++)
       {
        if(!islower(mail_id[i]) && !isdigit(mail_id[i]))
        {
            printf("Before @.it contain must lower case or digit.\n");
            n=1;
            break;
        }
       }
       if(n==1)
       continue;
    // check that '@' is not the last character
    if(at_pos == strlen(mail_id)-1)
    {
    printf("Mail id should not end with @.\n");
     repeat=1;
    continue;
    }
    // check domain does not start with '.'
    if(mail_id[at_pos+1] == '.')
    {
        printf("Domain should not start with '.'\n");
        repeat=1;
        continue;
    }
    // validate domain part
    int has_letter=0;
    int has_dot=0;
    int dot_count=0;
    for(int i=at_pos+1;mail_id[i]!='\0';i++)
    {
        if(isalpha(mail_id[i]))
        {
            has_letter=1;
        }
        if(mail_id[i] == '.')
        {
            has_dot=1;
            dot_count++;
        }
    }
    // domain must contain at least letter one letter
    if(has_letter==0)
    {
        printf("The domain start with any Alphabet.\n");
        repeat=1;
        continue;
    }
    // domain must contain at least one '.'
    if(has_dot==0)
    {
        printf("The domain should contain atleast one '.' \n");
        repeat=1;
        continue;
    }
    // domain should contain only one '.'
    if(dot_count!=1)
    {
        printf("The domain should contain only one '.' \n");
        repeat=1;
        continue;
    }
    // mail id should not end with '.'
    if(mail_id[strlen(mail_id)-1] == '.') 
    {
        printf("Mail id should not end with '.'\n");
        repeat=1;
        continue;
    }
}
    while(repeat);
    // check for dup mail id in add book
  for(int i = 0; i< addressbook->contact_count; i++)
  {
    if(strcmp(addressbook->contact_details[i].Mail_ID,mail_id)==0)
    {
        printf("This mail id already exists!.give different one\n");
        dup=1;
        break;
    }
  }
  // if not duplicate, mail is valid
  if(!dup)
  {
    printf("Mail id is valid\n");
  }
}while(dup);
}
// ----------------------------------------------------------------------------------------
// ============  LOAD CONTACTS FROM FILES =============================================================
void load_contacts(struct Address_book *addressbook) // function to load contacts from file
{
     // Open the file "contacts.txt" in read mode
    FILE *fp = fopen("contacts.txt", "r");

    // Check if the file exists
    if (fp == NULL)
    {
        printf(COLOR_YELLOW "[INFO] No existing contact file found. Starting fresh.\n" COLOR_RESET);
        addressbook->contact_count = 0;
        return; // Exit the function as no file to load
    }

    // Try to read the total number of contacts
    if (fscanf(fp, "#%d\n", &addressbook->contact_count) != 1)
    {
        printf(COLOR_RED "[ERROR] Corrupted contact file. Starting with an empty address book.\n" COLOR_RESET);
        addressbook->contact_count = 0;
        fclose(fp);
        return;
    }

    // Validate contact count
    if (addressbook->contact_count < 0 || addressbook->contact_count > 100) // Assuming max 100 contacts
    {
        printf(COLOR_RED "[ERROR] Invalid contact count in file. Resetting to 0.\n" COLOR_RESET);
        addressbook->contact_count = 0;
        fclose(fp);
        return;
    }

    // Loop through and read each contact's details
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        // Validate each contact line format
        if (fscanf(fp, "%[^,],%[^,],%[^\n]\n",
                   addressbook->contact_details[i].Name,
                   addressbook->contact_details[i].Mobile_number,
                   addressbook->contact_details[i].Mail_ID) != 3)
        {
            printf(COLOR_RED "[ERROR] Invalid format found in contact file. Truncating list at %d contacts.\n" COLOR_RESET, i);
            addressbook->contact_count = i; // Keep only the valid contacts read so far
            break;
        }
    }

    // Close the file after reading all data
    fclose(fp);

    // Inform the user that contacts have been successfully loaded
    printf(COLOR_GREEN "[SUCCESS] Contacts loaded successfully from file.\n" COLOR_RESET);
}

// ======================================================================
// =========== CREATEING CONTACTS FUNCTION ============================
void create_contact(struct Address_book *addressbook) // function to create contact
{
 int more = 1; // more to check if user wants add more contacts

    while (more)  
    {
        int n;
       // asking user how many contacts to create
        printf("How many contacts do you want to create? ");
        scanf("%d", &n);

        // Validate available space
        if (addressbook->contact_count + n > 100)
        {
            printf(COLOR_YELLOW "You can only add %d more contacts.\n" COLOR_RESET,
                   100 - addressbook->contact_count);
            continue; // Ask again
        }

        // loop for creating n contacts
        for (int i = 0; i < n; i++)
        {
            printf("\nCreating Contact %d...\n", addressbook->contact_count + 1);
           // get and validate name
            printf("Enter the name: ");
            char name[32];
            valid_name(name);
            strcpy(addressbook->contact_details[addressbook->contact_count].Name, name);
             // validate mobile number
            printf("Enter mobile number: ");
            char mobile_number[11];
            valid_mob(mobile_number, addressbook);
            strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, mobile_number);
             // validate mail id
            printf("Enter mail id: ");
            char mail_id[35];
            valid_mail_id(mail_id, addressbook);
            strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID, mail_id);

            printf(COLOR_GREEN "Contact %d created successfully!\n" COLOR_RESET, addressbook->contact_count + 1);

            addressbook->contact_count++;
        }

        printf(COLOR_GREEN "\n%d contacts created successfully!\n" COLOR_RESET, n);

        // Ask user if they want to add more
        do
        {
            printf("\nDo you want to add more contacts? (1-Yes / 0-No): ");
            scanf("%d", &more);
        } while (more != 0 && more != 1);
    }

    printf("\nReturning to main menu...\n");
}
// =============================================================================
//---------------- SEARCH BY NAME ---------------------------------------//
int search_name(struct Address_book *addressbook) // function to search name
{
   char name[30];
    printf("Enter the name for search: ");
    scanf(" %29[^\n]", name);

    int count = 0;
    int index[addressbook->contact_count];

    // Search all matching names
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcasecmp(addressbook->contact_details[i].Name, name) == 0)
        {
            index[count++] = i;
        }
    }

    if (count == 0)
    {
        printf(COLOR_RED "\n[INFO] No contact found with the name '%s'\n" COLOR_RESET, name);
        return -1;
    }

    // Display all found contacts
    printf("\n+-----+----------------------+-----------------+--------------------------------+\n");
    printf("| No  | Name                 | Mobile Number   | Mail ID                        |\n");
    printf("+-----+----------------------+-----------------+--------------------------------+\n");

    for (int k = 0; k < count; k++)
    {
        int i = index[k];
        printf("| %-3d | %-20s | %-15s | %-30s |\n",
               k + 1,
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }

    printf("+-----+----------------------+-----------------+--------------------------------+\n");

    // If only one match → return that index directly
    if (count == 1)
    {
        printf(COLOR_WHITE "\n[INFO] One contact found.\n" COLOR_RESET);
        return index[0];
    }

    // Multiple matches → ask user which one to edit
    int choice;
    do
    {
        printf("Enter the number (1-%d) of the contact you want to edit: ", count);
        scanf("%d", &choice);
        if (choice < 1 || choice > count)
        {
            printf(COLOR_RED "[ERROR] Invalid choice. Try again.\n" COLOR_RESET);
        }
    } while (choice < 1 || choice > count);

    return index[choice - 1]; // Return the correct index from original array
}

// ------------------------------------------------------------------------------------
//---------------- SEARCH BY MOBILE NUMBER ------------------------------------------
int search_mobile_number(struct Address_book *addressbook)
{
   char mobile_number[11];  // Array to store 
printf("Enter mobile number for search: ");  // Prompt user to enter mobile number
scanf(" %s",mobile_number);  // Read mobile number input

// Print table header
printf("+-----+----------------------+-----------------+--------------------------------+\n");
printf("| No  | Name                 | Mobile Number   | Mail ID                        |\n");
printf("+-----+----------------------+-----------------+--------------------------------+\n");

for(int i=0;i<addressbook->contact_count;i++)  // Loop through all contacts in the address book
{
     if(strcmp(addressbook->contact_details[i].Mobile_number,mobile_number)==0)  // Compare input mobile num with pres conta
     {
        // Print matching contact details
        printf("| %-3d | %-20s | %-15s | %-30s |\n",
           i+ 1,
           addressbook->contact_details[i].Name,
           addressbook->contact_details[i].Mobile_number,
           addressbook->contact_details[i].Mail_ID);

        printf("+-----+----------------------+-----------------+--------------------------------+\n");  // Print table footer
        return i;  // Return index of matched contact
     }
}
return -1;  //  if no matching mobile number found
}
int search_mail_id(struct Address_book *addressbook)
{
    char mail_id[35];  // Array to store 
printf("Enter mail_id for search: ");  //  user to enter mail ID for searching
scanf(" %[^\n]",mail_id);  // Read mail ID input with spaces

// Print table header
printf("+-----+----------------------+-----------------+--------------------------------+\n");
printf("| No  | Name                 | Mobile Number   | Mail ID                        |\n");
printf("+-----+----------------------+-----------------+--------------------------------+\n");

for(int i=0;i<addressbook->contact_count;i++)  // Loop through all contacts in the address book
{
     if(strcmp(addressbook->contact_details[i].Mail_ID,mail_id)==0)  // Check if mail ID matches
     {
        // Print the matching contact details in formatted table row
        printf("| %-3d | %-20s | %-15s | %-30s |\n",
           i+ 1,
           addressbook->contact_details[i].Name,
           addressbook->contact_details[i].Mobile_number,
           addressbook->contact_details[i].Mail_ID);

        // Print table footer after displaying the matching contact
        printf("+-----+----------------------+-----------------+--------------------------------+\n");
        return i;  // Return index of the matched contact
     }
}
return -1;  // Return -1 if no matching mail ID is found
}
//-----------------------------------------------------------------------------------------
/*==============   SEARCH CONTACTS  =====================================*/
void search_contacts(struct Address_book *addressbook)
{
    if (addressbook->contact_count == 0) {    // checking if avilable or not
        printf("[INFO] No contacts available to search.\n"); 
        return;
    }
// providing one menu to user for searching contact
    char again;   
    do {
        int choice;
        printf("\n=====================================\n");
        printf( COLOR_BLUE "     SEARCH CONTACT MENU\n" COLOR_RESET);
        printf("=====================================\n");
        printf("1. Name\n2. Mobile Number\n3. Mail ID\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline
 
        char query[50];
        int indices[100], count = 0;
       // asking user to select chices 
        if (choice == 1) {
            printf("Enter Name: ");
            scanf(" %[^\n]", query);
            for (int i = 0; i < addressbook->contact_count; i++)
                if (strcasecmp(addressbook->contact_details[i].Name, query) == 0)
                    indices[count++] = i;
        } else if (choice == 2) {
            printf("Enter Mobile Number: ");
            scanf(" %[^\n]", query);
            for (int i = 0; i < addressbook->contact_count; i++)
                if (strcmp(addressbook->contact_details[i].Mobile_number, query) == 0)
                    indices[count++] = i;
        } else if (choice == 3) {
            printf("Enter Mail ID: ");
            scanf(" %[^\n]", query);
            for (int i = 0; i < addressbook->contact_count; i++)
                if (strcasecmp(addressbook->contact_details[i].Mail_ID, query) == 0)
                    indices[count++] = i;
        } else if (choice == 4) {
            printf(COLOR_MAGENTA "Returning to main menu...\n" COLOR_RESET);
            return;
        } else {
            printf(COLOR_RED "[ERROR] Invalid input.\n" COLOR_RESET);
            continue;
        }

        if (count == 0) {
            printf(COLOR_RED "[INFO] No contacts found.\n" COLOR_RESET);
        } else {
            // Print all matching contacts in a clean table
            printf("+-----+----------------------+-----------------+--------------------------------+\n");
            printf("| No  | Name                 | Mobile Number   | Mail ID                        |\n");
            printf("+-----+----------------------+-----------------+--------------------------------+\n");

            for (int i = 0; i < count; i++) {
                int idx = indices[i];
                struct Contact_data *c = &addressbook->contact_details[idx];
                printf("| %-3d | %-20s | %-15s | %-30s |\n", i + 1, c->Name, c->Mobile_number, c->Mail_ID);
            }

            printf("+-----+----------------------+-----------------+--------------------------------+\n");
        }

        printf("\nDo you want to search another contact? (y/n): "); // asking continue 
        scanf(" %c", &again);
        again = tolower(again);

    } while (again == 'y'); // if continue perform again
}
//------------------------------------------------------------------------
/*=============== DISPLAY ALL CONTACTS ============================*/
void list_contacts(struct Address_book *addressbook)
{
  if(addressbook->contact_count == 0) {  // Check if there are no contacts 
    printf(COLOR_RED "[INFO] No contacts available.\n" COLOR_RESET); 
    return;  // Exit 
}

// Sort contacts by Name before listing
sort_contacts_by_name(addressbook);  // Call function to sort contacts alphabetically by name

char repeat;  // Variable to store user choice for repeating listing
do {
    // Print table header in cyan color
    printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
    printf(COLOR_CYAN "| No  | Name                 | Mobile Number   | Mail ID                        |\n" COLOR_RESET);
    printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);

    for(int i = 0; i < addressbook->contact_count; i++) {  // Loop through all contacts
        struct Contact_data *c = &addressbook->contact_details[i];  // Pointer to current contact
        printf(COLOR_YELLOW "| %-3d | %-20s | %-15s | %-30s |\n" COLOR_RESET, i+1, c->Name, c->Mobile_number, c->Mail_ID);  // Print contact details in green
    }

    // Print table footer in cyan color
    printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);

    printf("\n" COLOR_YELLOW "Do you want to continue listing contacts? (y/n): " COLOR_RESET);  // Prompt user in yellow
    scanf(" %c", &repeat);  // Read user choice
} while(repeat == 'y' || repeat == 'Y');  // Repeat if user enters 'y' or 'Y'
}
//--------------------------------------------------------------------------------------------------
void edit_contact(struct Address_book *addressbook)
{
    if (addressbook->contact_count == 0)  // Check if there are no contacts to edit
{
    printf(COLOR_RED "[INFO] No contacts available to edit.\n" COLOR_RESET);  // Display info message in red
    return;  // Exit the function as there are no contacts
}

char again;  // Variable to store user choice for editing another contact
do
{
    int choice, index = -1;  // Variables for menu choice and contact index
    // Display search menu
    printf(COLOR_CYAN "\n=====================================\n" COLOR_RESET);
    printf(COLOR_CYAN "    SEARCH CONTACT FOR EDITING       \n" COLOR_RESET);
    printf(COLOR_CYAN "=====================================\n" COLOR_RESET);
    printf(COLOR_YELLOW "1. Name\n2. Mobile Number\n3. Mail ID\n4. Exit\n" COLOR_RESET);
    printf("Enter your choice: ");
    scanf("%d", &choice);  // Read user's choice

    // Call appropriate search function based on user choice
    if (choice == 1) index = search_name(addressbook);
    else if (choice == 2) index = search_mobile_number(addressbook);
    else if (choice == 3) index = search_mail_id(addressbook);
    else if (choice == 4) { printf(COLOR_MAGENTA "Returning to Main Menu...\n" COLOR_RESET); return; }
    else { printf(COLOR_RED "[ERROR] Invalid input.\n" COLOR_RESET); continue; }

    if (index == -1)  // If no matching contact found
    {
        printf(COLOR_RED "[INFO] Contact not found.\n" COLOR_RESET);
        printf("Do you want to try again? (y/n): ");
        scanf(" %c", &again);
        again = tolower(again);
        continue;  // Go back to search menu
    }

    // Display the found contact details
    printf(COLOR_GREEN "\nContact Found:\n" COLOR_RESET);
    printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
    printf(COLOR_CYAN "| No  | Name                 | Mobile Number   | Mail ID                        |\n" COLOR_RESET);
    printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
    printf(COLOR_GREEN "| %-3d | %-20s | %-15s | %-30s |\n" COLOR_RESET,
           index + 1,
           addressbook->contact_details[index].Name,
           addressbook->contact_details[index].Mobile_number,
           addressbook->contact_details[index].Mail_ID);
    printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);

    char cont;  // Variable for continuing editing the same contact
    do
    {
        int option;  // Menu option for editing fields
        // Display edit options
        printf(COLOR_YELLOW "1. Edit Name\n2. Edit Mobile Number\n3. Edit Mail ID\n4. Edit All\n5. Exit\n" COLOR_RESET);
        printf("Enter your option: ");
        scanf("%d", &option);

        // Perform editing based on option
        if (option == 1)
        {
            char name[32];
            printf("Enter new name: ");
            valid_name(name);
            strcpy(addressbook->contact_details[index].Name, name);
            printf(COLOR_GREEN "[SUCCESS] Name updated successfully.\n" COLOR_RESET);
        }
        else if (option == 2)
        {
            char mobile_number[11];
            printf("Enter new mobile number: ");
            valid_mob(mobile_number, addressbook);
            strcpy(addressbook->contact_details[index].Mobile_number, mobile_number);
            printf(COLOR_GREEN "[SUCCESS] Mobile number updated successfully.\n" COLOR_RESET);
        }
        else if (option == 3)
        {
            char mail_id[35];
            printf("Enter new mail ID: ");
            valid_mail_id(mail_id, addressbook);
            strcpy(addressbook->contact_details[index].Mail_ID, mail_id);
            printf(COLOR_GREEN "[SUCCESS] Mail ID updated successfully.\n" COLOR_RESET);
        }
        else if (option == 4)
        {
            char name[32], mobile_number[11], mail_id[35];
            printf("Enter new name: ");
            valid_name(name);
            strcpy(addressbook->contact_details[index].Name, name);

            printf("Enter new mobile number: ");
            valid_mob(mobile_number, addressbook);
            strcpy(addressbook->contact_details[index].Mobile_number, mobile_number);

            printf("Enter new mail ID: ");
            valid_mail_id(mail_id, addressbook);
            strcpy(addressbook->contact_details[index].Mail_ID, mail_id);

            printf(COLOR_GREEN "[SUCCESS] All details updated successfully.\n" COLOR_RESET);
        }
        else if (option == 5) break;  // Exit editing loop
        else printf(COLOR_RED "[ERROR] Invalid option.\n" COLOR_RESET);

        // Display updated contact details
        printf(COLOR_MAGENTA "\nUpdated Contact:\n" COLOR_RESET);
        printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
        printf(COLOR_CYAN "| No  | Name                 | Mobile Number   | Mail ID                        |\n" COLOR_RESET);
        printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
        printf(COLOR_GREEN "| %-3d | %-20s | %-15s | %-30s |\n" COLOR_RESET,
               index + 1,
               addressbook->contact_details[index].Name,
               addressbook->contact_details[index].Mobile_number,
               addressbook->contact_details[index].Mail_ID);
        printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);

        printf("\nDo you want to continue editing this contact? (y/n): ");
        scanf(" %c", &cont);
        cont = tolower(cont);

    } while (cont == 'y');  // Continue editing the same contact

    printf("\nDo you want to edit another contact? (y/n): ");
    scanf(" %c", &again);
    again = tolower(again);

} while (again == 'y');  // Repeat editing for another contact

printf(COLOR_MAGENTA "Returning to Main Menu...\n" COLOR_RESET);  // Final message before exiting
}
/*============     DELETE CONTACT    ================================================================*/
void delete_contact(struct Address_book *addressbook) {
   if (addressbook->contact_count == 0) {  // Check if no contacts are available
    printf(COLOR_RED "[INFO] No contacts available to delete.\n" COLOR_RESET);  // Display message in red
    return;  // Exit function
}

char repeat;  // Variable to store user response for repeating deletion
do {
    int option;  // Variable for user search option
    // Display search menu
    printf(COLOR_CYAN "Search contact by:\n" COLOR_RESET);
    printf(COLOR_YELLOW "1. Name\n" COLOR_RESET);
    printf(COLOR_YELLOW "2. Mobile Number\n" COLOR_RESET);
    printf(COLOR_YELLOW "3. Email ID\n" COLOR_RESET);
    printf("select your option (1-3): ");
    scanf("%d", &option);
    getchar(); // Clear newline from input buffer

    char query[50];  // To store search query
    int indices[100], count = 0;  // Array to store matching contact indices and count

    switch (option) {  // Handle user search option
        case 1:  // Search by name
            printf("Enter name: ");
            scanf(" %[^\n]", query);
            for (int i = 0; i < addressbook->contact_count; i++)
                if (strcasecmp(addressbook->contact_details[i].Name, query) == 0)
                    indices[count++] = i;
            break;
        case 2:  // Search by mobile number
            printf("Enter mobile number: ");
            scanf(" %[^\n]", query);
            for (int i = 0; i < addressbook->contact_count; i++)
                if (strcmp(addressbook->contact_details[i].Mobile_number, query) == 0)
                    indices[count++] = i;
            break;
        case 3:  // Search by email ID
            printf("Enter email ID: ");
            scanf(" %[^\n]", query);
            for (int i = 0; i < addressbook->contact_count; i++)
                if (strcasecmp(addressbook->contact_details[i].Mail_ID, query) == 0)
                    indices[count++] = i;
            break;
        default:  // Handle invalid option
            printf(COLOR_RED "[INFO] Invalid option.\n" COLOR_RESET);
            continue;
    }

    if (count == 0) {  // If no matching contacts found
        printf(COLOR_RED "[INFO] No contacts found matching your query.\n" COLOR_RESET);
    } else {
        // Display all matching contacts
        printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
        printf(COLOR_CYAN "| No  | Name                 | Mobile Number   | Mail ID                        |\n" COLOR_RESET);
        printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);
        for (int i = 0; i < count; i++) {
            int idx = indices[i];
            printf(COLOR_GREEN "| %-3d | %-20s | %-15s | %-30s |\n" COLOR_RESET,
                   i + 1,
                   addressbook->contact_details[idx].Name,
                   addressbook->contact_details[idx].Mobile_number,
                   addressbook->contact_details[idx].Mail_ID);
        }
        printf(COLOR_CYAN "+-----+----------------------+-----------------+--------------------------------+\n" COLOR_RESET);

        // Ask which one to delete
        int choice;  // User selection for deletion
        printf(COLOR_YELLOW "Enter the number of the contact you want to delete: " COLOR_RESET);
        scanf("%d", &choice);

        if (choice < 1 || choice > count) {  // Validate choice
            printf(COLOR_RED "[INFO] Invalid choice. Deletion canceled.\n" COLOR_RESET);
        } else {
            int idx = indices[choice - 1];  // Get index of contact to delete
            for (int i = idx; i < addressbook->contact_count - 1; i++)  // Shift contacts left
                addressbook->contact_details[i] = addressbook->contact_details[i + 1];
            addressbook->contact_count--;  // Reduce contact count
            printf(COLOR_GREEN "[INFO] Contact deleted successfully!\n" COLOR_RESET);  // Success message
        }
    }

    // Ask user to repeat
    printf(COLOR_YELLOW "\nDo you want to delete another contact? (y/n to return main menu): " COLOR_RESET);
    scanf(" %c", &repeat);

  } while (repeat == 'y' || repeat == 'Y');  // Repeat deletion if user chooses 'y'
}
//------------------------------------------------------------------------------------------------------
/* ==========  SAVING CONTACTS FROM FILES AND CSV FILES ============================== */
void save_contacts(struct Address_book *addressbook)
{
     // Save to contacts.txt for program
    FILE *fp_txt = fopen("contacts.txt", "w");
    if (fp_txt == NULL)
    {
        printf("Error saving contacts to text file!\n");
        return;
    }
      // contacts are stored in text files
    fprintf(fp_txt, "#%d\n", addressbook->contact_count);
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fprintf(fp_txt, "%s,%s,%s\n",
                addressbook->contact_details[i].Name,
                addressbook->contact_details[i].Mobile_number,
                addressbook->contact_details[i].Mail_ID);
    }
    fclose(fp_txt);

    // Save to contacts.csv for Excel
    FILE *fp_csv = fopen("contacts.csv", "w");
    if (fp_csv == NULL)
    {
        printf(COLOR_RED "Error saving contacts to CSV file!\n" COLOR_RED);
        return;
    }
     // details are stored in excel sheet 
    fprintf(fp_csv, "Name,Mobile Number,Mail ID\n"); // Header for Excel
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fprintf(fp_csv, "%s,%s,%s\n",
                addressbook->contact_details[i].Name,
                addressbook->contact_details[i].Mobile_number,
                addressbook->contact_details[i].Mail_ID);
    }
    fclose(fp_csv);

    printf(COLOR_GREEN "Contacts saved successfully.. :)!\n" COLOR_RESET);
}
//=======================================================================================
