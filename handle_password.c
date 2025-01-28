/*
** EPITECH PROJECT, 2024
** B-PSU-100-LIL-1-1-mysudo-arthur.pierron
** File description:
** handle_password.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <crypt.h>
#include "my.h"

char *encrypt_password(const char *username,
    char *line, char *encrypted_password)
{
    char *token = NULL;

    if (strncmp(line, username, strlen(username)) == 0
    && line[strlen(username)] == ':') {
            token = strtok(line, ":");
            token = strtok(NULL, ":");
            if (token)
                encrypted_password = strdup(token);
        }
    return encrypted_password;
}

char *get_encrypted_password(const char *username)
{
    FILE *file = fopen("/etc/shadow", "r");
    char *line = NULL;
    size_t len = 0;
    char *encrypted_password = NULL;

    if (!file) {
        perror("Failed to open shadow file");
        return NULL;
    }
    while (getline(&line, &len, file) != -1)
        encrypted_password = encrypt_password(username,
        line, encrypted_password);
    free(line);
    fclose(file);
    return encrypted_password;
}

int check_password(const char *password, const char *encrypted_password)
{
    char *encrypted_input = crypt(password, encrypted_password);
    int result = strcmp(encrypted_input, encrypted_password);

    return result == 0;
}

void handle_auth_failure(int attempts, const char *encrypted_password)
{
    fprintf(stderr, "Authentication failed.\n");
    if (attempts >= 3) {
        fprintf(stderr, "Too many failed attempts. Exiting.\n");
        free((void *)encrypted_password);
        exit(EXIT_FAILURE);
    }
}

int authenticate_user(const char *user)
{
    char *encrypted_password = get_encrypted_password(user);
    int attempts = 0;
    char *password = NULL;

    if (!encrypted_password) {
        printf("Failed to retrieve encrypted password for user %s.\n", user);
        return -1;
    }
    while (attempts < 3) {
        printf("[my_sudo] password for %s: ", user);
        password = getpass("");
        if (check_password(password, encrypted_password)) {
            printf("Authentication successful.\n");
            free(encrypted_password);
            return 0;
        }
        attempts++;
        handle_auth_failure(attempts, encrypted_password);
    }
    return -1;
}
