#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

// This function handles the main search menu
void searchData() {
    int option;
    printf("\n==================== SEARCH CONTACT ====================\n");
    printf("Press 0 to cancel.\n");

    printf("Choose search criteria:\n");
    printf("  [1] By Phone Number\n");
    printf("  [2] By Name\n");
    printf("  [3] By City\n");
    printf("  [0] Cancel\n\n");

    printf("Enter your choice: ");
    if (scanf("%d", &option) != 1) { //Handle invalid input (non-numeric)
        printf("\nInvalid input! Please enter a number between 0-3.\n");
        while (getchar() != '\n'); //Clear input buffer
        return;
    }
    getchar(); 

    // Cancel if enters 0
    if (option == 0) {
        printf("Search canceled.\n");
        return;
    }

    // Call the appropriate search function based on user choice
    switch (option) {
        case 1: 
            searchByPhoneNo(); 
            break;
        case 2: 
            searchByName(); 
            break;
        case 3:
            searchByCity(); 
            break;
        default: 
            printf("\nInvalid Option!!!\n"); 
            break;
    }
    printf("========================================================\n\n");
}

// Search by Phone No.
void searchByPhoneNo() {
    struct Contact_Book contact;
    char phoneNo[12];
    int found = 0;

    printf("\n==================== SEARCH BY PHONE ====================\n");
    printf("Press 0 to cancel.\n");

    //Input and validation
    while (1) {
        printf("Enter Phone No (partial or full): ");
        fgets(phoneNo, sizeof(phoneNo), stdin);
        removeNewline(phoneNo);
        trimSpaces(phoneNo);

        //Cancel check
        if (strcmp(phoneNo, "0") == 0) {
            printf("Search canceled.\n");
            return;
        }

        //Empty input check
        if (strlen(phoneNo) == 0) {
            printf("Phone number cannot be empty!\n");
            continue;
        }

        //Only digit check
        int isDigitOnly = 1;
        for (int i = 0; phoneNo[i] != '\0'; i++) {
            if (!isdigit((unsigned char)phoneNo[i])) {
                isDigitOnly = 0;
                break;
            }
        }

        if (!isDigitOnly) {
            printf("Phone number must contain digits only!\n");
            continue;
        }

        break; //valid input
    }

    FILE *fp = fopen("Contact.txt", "r");
    if (!fp) { 
        printf("No contact file found. Add a contact first.\n"); 
        return; 
    }

    char line[200];

    while (fgets(line, sizeof(line), fp)) {
        int parsed = sscanf(line, "%49[^|]|%16[^|]|%29[^\n]", contact.name, contact.phoneNo, contact.city);
        trimSpaces(contact.name);
        trimSpaces(contact.city);

        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)) {
            printf("Warning: Corrupted line skipped: %s", line);
            continue;
        }

        if (strstr(contact.phoneNo, phoneNo)) {
            printf("\nFound: %s | %s | %s\n", contact.name, contact.phoneNo, contact.city);
            found = 1;
        }
    }

    if (!found){
        printf("\nNo contact found with that number.\n");
    }

    fclose(fp);
}

//Search by Name
void searchByName() {
    struct Contact_Book contact;
    char curr_name[50];
    int found = 0;

    printf("\n==================== SEARCH BY NAME ====================\n");
    printf("Press 0 to cancel.\n");

    while (1) {
        printf("Enter Name (partial or full): ");
        fgets(curr_name, sizeof(curr_name), stdin);
        removeNewline(curr_name);
        trimSpaces(curr_name);

        if (strcmp(curr_name, "0") == 0) { 
            printf("Search canceled.\n"); 
            return; 
        }

        if (!isValidNameOrCity(curr_name)) {
            printf("Invalid Name! Name cannot be empty, contain digits, or '|'.\n");
            continue;
        }

        break; //valid input
    }

    FILE *fp = fopen("Contact.txt", "r");
    if (!fp) { 
        printf("No contact file found. Add a contact first.\n"); 
        return; 
    }

    char line[200];
    while (fgets(line, sizeof(line), fp)) {
        int parsed = sscanf(line, "%49[^|]|%16[^|]|%29[^\n]",contact.name, contact.phoneNo, contact.city);

        trimSpaces(contact.name);
        trimSpaces(contact.city);

        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)) {
            printf("Warning: Corrupted line skipped: %s", line);
            continue;
        }

        if (containsIgnoreCase(contact.name, curr_name)) {
            printf("\nFound: %s | %s | %s\n", contact.name, contact.phoneNo, contact.city);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo contact found with that name.\n");

    fclose(fp);
}

// Search by City
void searchByCity() {
    struct Contact_Book contact;
    char curr_city[50];
    int found = 0;

    printf("\n==================== SEARCH BY CITY ====================\n");
    printf("Press 0 to cancel.\n");

    while (1) {
        printf("Enter City (partial or full): ");
        fgets(curr_city, sizeof(curr_city), stdin);
        removeNewline(curr_city);
        trimSpaces(curr_city);

        if (strcmp(curr_city, "0") == 0) { 
            printf("Search canceled.\n"); 
            return; 
        }

        if (!isValidNameOrCity(curr_city)) {
            printf("Invalid City! City cannot be empty, contain digits, or '|'.\n");
            continue;
        }

        break; //valid input
    }

    FILE *fp = fopen("Contact.txt", "r");
    if (!fp) { 
        printf("No contact file found. Add a contact first.\n"); 
        return; 
    }

    char line[200];
    while (fgets(line, sizeof(line), fp)) {
        int parsed = sscanf(line, "%49[^|]|%16[^|]|%29[^\n]",contact.name, contact.phoneNo, contact.city);

        trimSpaces(contact.name);
        trimSpaces(contact.city);

        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)) {
            printf("Warning: Corrupted line skipped: %s", line);
            continue;
        }

        if (containsIgnoreCase(contact.city, curr_city)) {
            printf("\nFound: %s | %s | %s\n", contact.name, contact.phoneNo, contact.city);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo contact found with that city.\n");

    fclose(fp);
}
