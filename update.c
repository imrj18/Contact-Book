#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

//THis function updates an existing contact by phone number
void updateData() {
    char num[12];
    printf("\n==================== UPDATE CONTACT ====================\n");
    printf("Press 0 to cancel.\n");

    // Input and validation for phone number
    while (1) {
        printf("Enter Phone No. to update: ");
        fgets(num, sizeof(num), stdin);
        removeNewline(num);
        trimSpaces(num);

        if (strcmp(num, "0") == 0) {
            printf("Operation canceled.\n");
            return;
        }

        //Checking phone no. is valid or not
        if (isValidPhoneNo(num)) break;
        printf("Invalid Format! Enter exactly 10 digits.\n");
    }

    //Checking phone no. is exist or not
    if (!isPhoneNoExists(num)) {
        printf("Phone No. does not exist!\n");
        return;
    }

    //Taking backup
    createBackupFile();

    FILE *fp = fopen("Contact.txt", "r");
    FILE *copyFp = fopen("CopyContact.txt", "w");
    if (!fp || !copyFp) {
        printf("Error opening file.\n");
        if (fp) fclose(fp);
        if (copyFp) fclose(copyFp);
        return;
    }

    struct Contact_Book contact;
    char line[200];
    int updated = 0;

    while (fgets(line, sizeof(line), fp)) {
        int parsed = sscanf(line, "%49[^|]|%16[^|]|%29[^\n]", contact.name, contact.phoneNo, contact.city);

        trimSpaces(contact.name);
        trimSpaces(contact.city);

        // Skip corrupted or invalid lines
        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)) {
            printf("Warning: Corrupted line skipped: %s", line);
            continue;
        }

        // Found the contact to update
        if (strcmp(contact.phoneNo, num) == 0) {
            char newName[50], newCity[30], newPhone[17];
            int option;

            strcpy(newName, contact.name);
            strcpy(newCity, contact.city);
            strcpy(newPhone, contact.phoneNo);

            // Update Name
            printf("\nDo you want to update Name? (1=Yes, 0=No): ");
            scanf("%d", &option); getchar();
            if (option == 1) {
                while (1) {
                    printf("Enter new Name: ");
                    fgets(newName, sizeof(newName), stdin);
                    removeNewline(newName);
                    trimSpaces(newName);

                    if (!isValidNameOrCity(newName)) {
                        printf("Invalid Name! Cannot contain numbers or '|'. Enter again.\n");
                    } else break;
                }
            }

            //Update City
            printf("Do you want to update City? (1=Yes, 0=No): ");
            scanf("%d", &option); getchar();
            if (option == 1) {
                while (1) {
                    printf("Enter new City: ");
                    fgets(newCity, sizeof(newCity), stdin);
                    removeNewline(newCity);
                    trimSpaces(newCity);

                    if (!isValidNameOrCity(newCity)) {
                        printf("Invalid City! Cannot contain numbers or '|'. Enter again.\n");
                    } else break;
                }
            }

            // Update Phone
            printf("Do you want to update Phone No.? (1=Yes, 0=No): ");
            scanf("%d", &option); getchar();
            if (option == 1) {
                while (1) {
                    printf("Enter new Phone No.: ");
                    fgets(newPhone, sizeof(newPhone), stdin);
                    removeNewline(newPhone);
                    trimSpaces(newPhone);

                    if (!isValidPhoneNo(newPhone)) {
                        printf("Invalid phone number. Enter exactly 10 digits.\n");
                    } else if (isPhoneNoExists(newPhone)) {
                        printf("Phone number already exists. Try a different one.\n");
                    } else break;
                }
            }

            strcpy(contact.name, newName);
            strcpy(contact.city, newCity);
            strcpy(contact.phoneNo, newPhone);
            updated = 1;
        }

        // Write contact (updated or not) to new file
        fprintf(copyFp, "%s|%s|%s\n", contact.name, contact.phoneNo, contact.city);
    }

    fclose(fp);
    fclose(copyFp);
    remove("Contact.txt");
    rename("CopyContact.txt", "Contact.txt");

    if (updated)
        printf("\nContact updated successfully!\n");
    else
        printf("\nNo contact was updated (possibly skipped due to data issue).\n");

    printf("========================================================\n\n");
}
