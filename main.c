#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

//This is main function
int main() {
    while (1) {
        printf("\n========================================\n");
        printf("               CONTACT BOOK               \n");
        printf("========================================\n\n");

        printf("Choose an operation:\n\n");
        printf("  [1] Add Contact\n");
        printf("  [2] Search Contact\n");
        printf("  [3] Show All Contact\n");
        printf("  [4] Delete Contact\n");
        printf("  [5] Update Contact\n");
        printf("  [0] Exit\n\n");

        printf("Enter your choice: ");
        int option;
        if (scanf("%d", &option) != 1) {  // for invalid input
            printf("\nInvalid input! Please enter a number between 0-5.\n");
            while (getchar() != '\n'); // clear input buffer
            continue;
        }
        getchar();

        if (option == 0) { // Exit from program
            printf("\nExiting program. Goodbye!\n");
            break;
        }

        printf("\n----------------------------------------\n");
        chooseOption(option); // Call function to execute chosen option
        printf("\n----------------------------------------\n");
    }

    return 0;
}

//This function is used for choosing options from menu
void chooseOption(int option) {
    switch (option) {
        case 1:
            printf("\n[ ADD NEW CONTACT ]\n");
            addData(); // Call addData function
            break;

        case 2:
            printf("\n[ SEARCH CONTACT ]\n");
            searchData(); // Call searchData function
            break;

        case 3:
            printf("\n[ SHOW ALL CONTACTS ]\n");
            showData(); // Call showData function
            break;

        case 4:
            printf("\n[ DELETE CONTACT ]\n");
            deleteData(); // Call deleteData function
            break;

        case 5:
            printf("\n[ UPDATE CONTACT ]\n");
            updateData(); // Call updateData function
            break;

        default:
            printf("\nInvalid Choice! Please enter a number between 0 and 5.\n");
            break;
    }
    printf("\n");
}

//This function removes trailing newline character from string
void removeNewline(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
    }
}

//This function checks whether a phone number already exists in the contact file
int isPhoneNoExists(const char *num) {
    struct Contact_Book contact;
    char line[200];
    FILE *checkFp = fopen("Contact.txt", "r"); // Open file in read mode

    if (checkFp == NULL){
        return 0; // File not found, number doesn't exist
    }

    while (fgets(line, sizeof(line), checkFp)) {
        int parsed = sscanf(line, " %49[^|]|%16[^|]|%29[^\n]",contact.name, contact.phoneNo, contact.city);
        trimSpaces(contact.name);
        trimSpaces(contact.city);

        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)){
            printf("Warning: Corrupted line skipped: %s", line);
            continue; // skip corrupted lines
        }

        if (strcmp(contact.phoneNo, num) == 0) {
            printf("\nFound: %s | %s | %s\n", contact.name, contact.phoneNo, contact.city);
            fclose(checkFp);
            return 1;
        }
    }
    fclose(checkFp);
    return 0; // Number does not exist
}

//This function checks whether the phone number entered is valid (exactly 10 digits)
int isValidPhoneNo(const char *num) {
    int len = strlen(num);
    if (len == 10) {
        for (int i = 0; i < len; i++) {
            if (!isdigit(num[i])) { // Check each character
                return 0; // Invalid if not a digit
            }
        }
        return 1; // Valid phone number
    }
    return 0; // Invalid length
}

//This function checks whether a string contains another string, ignoring case
int containsIgnoreCase(const char *curr_text, const char *search_text) {
    char lowerText[200], lowerSearch[200];
    int i;

    // Convert curr_text to lowercase
    for (i = 0; curr_text[i] && i < sizeof(lowerText) - 1; i++) {
        lowerText[i] = tolower(curr_text[i]);
    }
    lowerText[i] = '\0';

    // Convert search_text to lowercase
    for (i = 0; search_text[i] && i < sizeof(lowerSearch) - 1; i++) {
        lowerSearch[i] = tolower(search_text[i]);
    }
    lowerSearch[i] = '\0';

    return strstr(lowerText, lowerSearch) != NULL; // Check substring
}

// Remove leading and trailing spaces
void trimSpaces(char *str) {
    int i = 0, j = 0;
    int len = strlen(str);

    // Remove leading spaces
    while (isspace((unsigned char)str[i])){
        i++;
    }
    // Remove trailing spaces
    j = len - 1;
    while (j >= i && isspace((unsigned char)str[j])){
        j--;
    }

    // Shift trimmed string to start
    int k = 0;
    for (; i <= j; i++, k++){
        str[k] = str[i];
    }
    str[k] = '\0';
}

// Check if string is empty or contains only spaces
int isEmptyOrSpaces(const char *str) {
    while (*str) {
        if (!isspace((unsigned char)*str)){
            return 0; //Contains character(False)
        }
        str++;
    }
    return 1; //Space or empty(True)
}

// Helper to check if a string contains only letters, spaces, and no '|'
int isValidNameOrCity(const char *str) {
    if (isEmptyOrSpaces(str)){
        return 0; // empty or spaces only
    }
    for (int i = 0; str[i]; i++) {
        if (isdigit(str[i]) || str[i] == '|'){
            return 0; //Contains digit or "|"
        }
    }
    return 1;
}

//This functions create backup file of original file
void createBackupFile() {
    FILE *src = fopen("Contact.txt", "r");
    FILE *dest = fopen("BackupContact.txt", "w");

    if (!src) {
        printf("No source file found. Skipping backup.\n");
        return;
    }
    if (!dest) {
        printf("Error: Unable to create backup file!\n");
        fclose(src);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), src)) {
        fputs(line, dest); //Copying data from src file to dest file
    }

    fclose(src);
    fclose(dest);
    printf("[Backup created successfully -> BackupContact.txt]\n");
}
