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

char *get_user(char **env)
{
    char *username = NULL;

    if (env == NULL) {
        fprintf(stderr, "Error: env is NULL\n");
        exit(84);
    }
    for (int i = 0; env[i] != NULL; i++) {
        if (strncmp(env[i], "LOGNAME=", 8) == 0) {
            username = strdup(env[i] + 8);
            break;
        }
    }
    if (!username) {
        fprintf(stderr, "Error: LOGNAME variable not found\n");
        exit(84);
    }
    return username;
}

int main(int ac, char **av, char **env)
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
    str = handle_flags(ac, av, env);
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
