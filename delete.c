#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

//This function Deletes a contact using the provided phone number
void deleteData() {
    char phoneNo[12];
    printf("\n==================== DELETE CONTACT ====================\n");
    printf("Press 0 to cancel.\n");

    //Phone Number
    while (1) {
        printf("Enter Phone No. to delete: ");
        fgets(phoneNo, sizeof(phoneNo), stdin);
        removeNewline(phoneNo);
        trimSpaces(phoneNo);

        //Return to main option
        if (strcmp(phoneNo, "0") == 0) {
            printf("Operation canceled.\n");
            return;
        }

        //Checking no. is valid or not
        if (isValidPhoneNo(phoneNo)) break;
        printf("Invalid Format! Enter exactly 10 digits.\n");
    }

    //checking phone no. exist or not
    if (!isPhoneNoExists(phoneNo)) {
        printf("Phone No. does not exist!\n");
        return;
    }

    //Conformation befroe deletion
    int choice;
    printf("\nAre you sure you want to delete? (1=Yes, 0=No): ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input. Operation canceled.\n");
        while (getchar() != '\n'); 
        return;
    }
    getchar();
    if (choice != 1) {
        printf("Deletion canceled.\n");
        return;
    }

    //Taking Backup
    createBackupFile();

    FILE *fp = fopen("Contact.txt", "r");
    FILE *copyFp = fopen("CopyContact.txt", "w");
    if (!fp || !copyFp) {
        printf("Error opening file.\n");
        return;
    }

    struct Contact_Book contact;
    char line[200];

    while (fgets(line, sizeof(line), fp)) {
        int parsed = sscanf(line, "%49[^|]|%16[^|]|%29[^\n]", contact.name, contact.phoneNo, contact.city);

        trimSpaces(contact.name);
        trimSpaces(contact.city);

        // Skip corrupted lines or empty names/cities
        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)) {
            printf("Warning: Corrupted line skipped: %s", line);
            continue;
        }

        //Compare phone no.
        if (strcmp(contact.phoneNo, phoneNo) != 0) {
            fprintf(copyFp, "%s|%s|%s\n", contact.name, contact.phoneNo, contact.city);
        }
    }

    fclose(fp);
    fclose(copyFp);
    remove("Contact.txt");
    rename("CopyContact.txt", "Contact.txt");

    printf("Contact deleted successfully.\n");
    printf("========================================================\n\n");
}
