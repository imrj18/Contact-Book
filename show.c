#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

//This function displays all the contacts stored in the file
void showData() {
    printf("\n==================== ALL CONTACTS ====================\n");
    FILE *fp = fopen("Contact.txt", "r");
    if (!fp) {
        printf("No contact file found. Add a contact first.\n\n");
        return;
    }

    struct Contact_Book contact;
    char line[200];
    int idx = 1;
    int hasData = 0;

    while (fgets(line, sizeof(line), fp)) {
        int parsed = sscanf(line, "%49[^|]|%16[^|]|%29[^\n]", contact.name, contact.phoneNo, contact.city);

        trimSpaces(contact.name);
        trimSpaces(contact.city);

        // Skip corrupted lines
        if (parsed != 3 || isEmptyOrSpaces(contact.name) || isEmptyOrSpaces(contact.city)) {
            printf("Warning: Corrupted line skipped: %s", line);
            continue;
        }

        hasData = 1;
        printf("%d. %s|%s|%s\n", idx, contact.name, contact.phoneNo, contact.city);
        idx++;
    }

    if (!hasData) {
        printf("No contacts found.\n");
    }

    fclose(fp);
    printf("========================================================\n\n");
}
