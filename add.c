#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

// This function adds a new contact to the contact book
void addData() {
    struct Contact_Book contacts;
    FILE *fp;

    printf("\n==================== ADD NEW CONTACT ====================\n");
    printf("Press 0 at any point to cancel the operation.\n");

    //Name
    while (1) {
        printf("Enter Name: ");
        fgets(contacts.name, sizeof(contacts.name), stdin);
        removeNewline(contacts.name);
        trimSpaces(contacts.name);

        if (strcmp(contacts.name, "0") == 0) {
            printf("Operation canceled.\n");
            return;
        }

        if (!isValidNameOrCity(contacts.name)) {
            printf("Invalid Name! Name cannot contain numbers or '|'. Enter again.\n");
        } else {
            break;
        }
    }

    //Phone Number
    while (1) {
        printf("Enter Phone No.: ");
        fgets(contacts.phoneNo, sizeof(contacts.phoneNo), stdin);
        removeNewline(contacts.phoneNo);
        trimSpaces(contacts.phoneNo);

        if (strcmp(contacts.phoneNo, "0") == 0) {
            printf("Operation canceled.\n");
            return;
        }

        if (!isValidPhoneNo(contacts.phoneNo)) {
            printf("Invalid format! Enter exactly 10 digits.\n");
        } else if (isPhoneNoExists(contacts.phoneNo)) {
            printf("Phone number already exists! Please enter a different number.\n");
        } else {
            break;
        }
    }

    //City
    while (1) {
        printf("Enter City: ");
        fgets(contacts.city, sizeof(contacts.city), stdin);
        removeNewline(contacts.city);
        trimSpaces(contacts.city);

        if (strcmp(contacts.city, "0") == 0) {
            printf("Operation canceled.\n");
            return;
        }

        if (!isValidNameOrCity(contacts.city)) {
            printf("Invalid City! City cannot contain numbers or '|'. Enter again.\n");
        } else {
            break;
        }
    }

    //taking backup
    createBackupFile();

    //Write to file
    fp = fopen("Contact.txt", "a");
    if (!fp) {
        printf("Error opening file to save contact.\n");
        return;
    }

    fprintf(fp, "%s|%s|%s\n", contacts.name, contacts.phoneNo, contacts.city);
    fclose(fp);

    printf("\nContact added successfully!\n");
    printf("========================================================\n\n");
}
