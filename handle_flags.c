/*
** EPITECH PROJECT, 2024
** B-PSU-100-LIL-1-1-mysudo-arthur.pierron
** File description:
** handle_flags.c
*/

#include "my.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char *flag_u(int ac, char **av, int *i)
{
    char *username = NULL;

    if ((*i) + 1 < ac) {
        username = av[(*i) + 1];
        i++;
    } else {
        fprintf(stderr, "Error: -u flag requires a username argument\n");
        exit(84);
    }
    return username;
}

char *handle_flags(int ac, char **av, char **env)
{
    char *username = NULL;

    for (int i = 1; i < ac; i++)
        if (strcmp(av[i], "-u") == 0)
            username = flag_u(ac, av, &i);
    if (username == NULL)
        username = get_user(env);
    return username;
}
