#ifndef CONTACT_H
#define CONTACT_H

struct Contact_Book {
    char name[50];
    char phoneNo[12];
    char city[30];
};

// Function declarations
void chooseOption(int);
void addData();
void showData();
void deleteData();
void updateData();
void searchData();
void removeNewline(char *);
int isValidPhoneNo(const char *);
int isPhoneNoExists(const char *);
void searchByPhoneNo();
void searchByName();
void searchByCity();
int containsIgnoreCase(const char *, const char *);
int isEmptyOrSpaces(const char *);
void trimSpaces(char *);
int isValidNameOrCity(const char *);
void createBackupFile();

#endif