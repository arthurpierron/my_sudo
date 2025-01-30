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

char *extract_username(char *line, unsigned int uid)
{
    char *token = strtok(line, ":");
    int user_id = 0;

    for (int i = 0; token && i < 2; i++)
        token = strtok(NULL, ":");
    if (!token)
        return NULL;
    user_id = atoi(token);
    if (user_id == (int)uid)
        return strdup(line);
    return NULL;
}

char *get_user(void)
{
    FILE *file = fopen("/etc/passwd", "r");
    char *line = NULL;
    char *username = NULL;
    size_t len = 0;
    unsigned int uid = geteuid();

    if (!file)
        exit(84);
    while (getline(&line, &len, file) != -1) {
        username = extract_username(line, uid);
        if (username)
            break;
    }
    free(line);
    fclose(file);
    if (!username) {
        fprintf(stderr, "Error: User not found in /etc/passwd\n");
        exit(84);
    }
    return username;
}

int main(int ac, char **av)
{
    char *str = NULL;

    if (ac < 2) {
        print_usage();
        return 84;
    }
    if (strcmp(av[1], "-h") == 0) {
        print_usage();
        return 0;
    }
    str = get_user();
    if (strcmp("root", str) != 0)
        if (authenticate_user(str) != 0)
            return 84;
    if (parse_suoders(str) == false) {
        fprintf(stderr, "%s is not in the my_sudoers file.\n", str);
        return 0;
    }
    my_exec(av[1], &av[1]);
    return 0;
}
