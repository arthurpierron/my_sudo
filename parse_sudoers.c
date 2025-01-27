/*
** EPITECH PROJECT, 2024
** B-PSU-100-LIL-1-1-mysudo-arthur.pierron
** File description:
** parse_sudoers.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <crypt.h>
#include <stdbool.h>
#include "my.h"

bool get_rights(const char *username,
    char *line, bool rights)
{
    char **tab = my_str_to_word_array(line, " =(:)\n#\t");

    if (tab[0] != NULL && strcmp(tab[0], username) == 0)
        if (tab[1] != NULL && strcmp(tab[1], "ALL") == 0 &&
            tab[2] != NULL && strcmp(tab[2], "ALL") == 0 &&
            tab[3] != NULL && strcmp(tab[3], "ALL") == 0)
            rights = true;
    return rights;
}

bool parse_suoders(const char *username)
{
    FILE *file = fopen("/etc/sudoers", "r");
    char *line = NULL;
    size_t len = 0;
    bool rights = false;

    if (!file) {
        perror("Failed to open sudoers file");
        return NULL;
    }
    while (getline(&line, &len, file) != -1) {
        rights = get_rights(username, line, rights);
        if (rights)
            break;
    }
    free(line);
    fclose(file);
    return rights;
}
