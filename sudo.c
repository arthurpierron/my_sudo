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
    str = getlogin();
    if (strcmp("root", str) != 0)
        if (authenticate_user(str) != 0)
            return 84;
    if (parse_suoders(str) == false)
        fprintf(stderr, "%s is not in the my_sudoers file.\n", str);
    my_exec(av[1], &av[1]);
    return 0;
}
