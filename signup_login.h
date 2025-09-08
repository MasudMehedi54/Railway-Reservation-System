#ifndef SIGNUP_LOGIN_H
#define SIGNUP_LOGIN_H

#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50


void signup();
int login();
int check_credentials(const char *username, const char *password);

#endif // SIGN_UP_LOGIN_H
