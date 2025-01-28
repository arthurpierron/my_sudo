/*
** EPITECH PROJECT, 2024
** my_word_array
** File description:
** task04
*/

#include <stdio.h>
#include <stdlib.h>
#include "my.h"
#include <string.h>

int nb_count(char const *str, char *separ, int i, int j)
{
    if (str[i] == separ[j])
        return 1;
    return 0;
}

int count_mot(char const *str, char *separ)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++)
        for (int j = 0; separ[j] != '\0'; j++)
            count += nb_count(str, separ, i, j);
    return count;
}

char **my_str_to_word_array_sudo(const char *str, char *sep)
{
    int size = count_mot(str, sep);
    char **tab = malloc(sizeof(char *) * (size + 2));
    int j = 0;
    int start = 0;

    if (!tab)
        return NULL;
    for (int i = 0; str[i] != '\0'; i++) {
        if (strchr(sep, str[i]) != NULL) {
            tab[j] = strndup(str + start, i - start);
            start = i + 1;
            j++;
        }
    }
    tab[j] = strndup(str + start, strlen(str) - start);
    tab[j + 1] = NULL;
    return tab;
}
