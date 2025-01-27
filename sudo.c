/*
** EPITECH PROJECT, 2024
** B-PSU-100-LIL-1-1-mysudo-arthur.pierron
** File description:
** sudo.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <crypt.h>
#include "my.h"
void print_usage(void)
{
    printf("Usage: ./my_sudo [-ugEs] [command [args ...]]\n");
}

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

int authenticate_user(const char *username)
{
    char *encrypted_password = get_encrypted_password(username);
    char *password = getpass("");
    char *encrypted_input = crypt(password, encrypted_password);
    int result = 0;

    if (!encrypted_password) {
        printf("Failed to retrieve encrypted ");
        printf("password for user %s.\n", username);
        return -1;
    }
    result = strcmp(encrypted_input, encrypted_password);
    free(encrypted_password);
    if (result == 0) {
        printf("Authentication successful.\n");
        return 0;
    } else {
        fprintf(stderr, "Authentication failed.\n");
        return -1;
    }
}

int main(int ac, char **av)
{
    if (ac < 2) {
        print_usage();
        return 84;
    }
    if (strcmp(av[1], "-h") == 0) {
        print_usage();
        return 0;
    }
    printf("[my_sudo] password for %s: ", getlogin());
    if (authenticate_user(getlogin()) != 0)
        return 84;
    if (parse_suoders(getlogin()) == false)
        fprintf(stderr, "%s is not in the my_sudoers file.\n", getlogin());
}
