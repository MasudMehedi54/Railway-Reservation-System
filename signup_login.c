#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"signup_login.h"


//definition of signup-login
void signup() {

    char username[MAX_USERNAME_LENGTH], password[MAX_PASSWORD_LENGTH];

    printf("\n--- Signup ---\n");
    printf("Enter a username: ");
    fgets(username, MAX_USERNAME_LENGTH, stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline character

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    // Save the username and password to the file
    FILE *file = fopen("userinfo.txt", "a");
    if (file == NULL) {
        printf("Error opening file");
        return;
    }

    fprintf(file, "%s %s\n", username, password);
    fclose(file);

     system("CLS");
    printf("Signup successful!\n\n");
}

int login() {
    char username[MAX_USERNAME_LENGTH], password[MAX_PASSWORD_LENGTH];

    printf("\n--- Login ---\n");
    printf("Enter your username: ");
    fgets(username, MAX_USERNAME_LENGTH, stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline character

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    if (check_credentials(username, password)) {

        system("CLS");
        printf("Login successful! Welcome, %s!\n\n", username);
        return 1;
    } else {
        printf("Invalid username or password. Please try again.\n\n");
        return 0;
    }
}

int check_credentials(const char *username, const char *password) {
    char file_username[MAX_USERNAME_LENGTH], file_password[MAX_PASSWORD_LENGTH];

    FILE *file = fopen("userinfo.txt", "r");
    if (file == NULL) {
        printf("Error opening file");
        return 0;
    }

    while (fscanf(file, "%s %s", file_username, file_password) != EOF) {
        if (strcmp(username, file_username) == 0 && strcmp(password, file_password) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}


