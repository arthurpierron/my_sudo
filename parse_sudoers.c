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


static bool clean_and_compare_member(char *member, const char *username)
{
    size_t len_member = strlen(member);

    if (len_member > 0 && member[len_member - 1] == '\n')
        member[len_member - 1] = '\0';
    return strcmp(member, username) == 0;
}

bool process_group_members(char **members, const char *username)
{
    char *member = NULL;

    for (int i = 0; members[i] != NULL; i++) {
        member = strdup(members[i]);
        if (!member)
            return false;
        if (clean_and_compare_member(member, username)) {
            free(member);
            return true;
        }
        free(member);
    }
    return false;
}

bool process_group_line(char *line, const char *groupname,
    const char *username)
{
    char **tab = my_str_to_word_array_sudo(line, ":");
    bool found = false;
    char **members = NULL;

    if (!tab)
        return false;
    if (tab[0] && strcmp(tab[0], groupname) == 0 && tab[3]) {
        members = my_str_to_word_array_sudo(tab[3], ",");
        if (members)
            found = process_group_members(members, username);
    }
    return found;
}

bool is_user_in_group_gshadow(const char *username, const char *groupname)
{
    FILE *file = fopen("/etc/gshadow", "r");
    char *line = NULL;
    size_t len = 0;
    bool found = false;

    if (!file) {
        perror("Failed to open /etc/gshadow");
        return false;
    }
    while (getline(&line, &len, file) != -1) {
        found = process_group_line(line, groupname, username);
        if (found)
            break;
    }
    free(line);
    fclose(file);
    return found;
}

bool get_rights(const char *username,
    char *line, bool rights)
{
    char **tab = my_str_to_word_array_sudo(line, " =(:)\n#\t");

    if (!tab)
        return false;
    if (tab[0] != NULL && strcmp(tab[0], username) == 0)
        rights = true;
    if (tab[0] && tab[0][0] == '%' &&
    is_user_in_group_gshadow(username, &tab[0][1]))
        rights = true;
    free(tab);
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
        return false;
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
