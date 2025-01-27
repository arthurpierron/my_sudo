/*
** EPITECH PROJECT, 2024
** my_word_array
** File description:
** task04
*/

#include <stdio.h>
#include <stdlib.h>
#include "my.h"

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

void condition(char **tab, char const *str, int len_mot, int j)
{
    for (int i = 0; str[i] != '\0'; i += 1) {
        if ((str[i] >= 'A' && str[i] <= 'Z') ||
            (str[i] >= 'a' && str[i] <= 'z') || str[i] == '\'') {
            len_mot += 1;
            continue;
        }
        if (len_mot > 0) {
            tab[j] = malloc(sizeof(char) * (len_mot + 1));
            my_strncpy(tab[j], &str[i - len_mot], len_mot);
            j++;
            len_mot = 0;
        }
    }
    if (len_mot > 0) {
        tab[j] = malloc(sizeof(char) * (len_mot + 1));
        my_strncpy(tab[j], &str[my_strlen(str) - len_mot], len_mot);
    }
}

char **my_str_to_word_array(char const *str, char *sep)
{
    int len_mot = 0;
    int size = count_mot(str, sep);
    char **tab = malloc(sizeof(char *) * (size + 2));
    int j = 0;

    if (!tab)
    return NULL;
    for (int i = 0; i <= size; i++)
        tab[i] = NULL;
    condition(tab, str, len_mot, j);
    tab[size + 1] = NULL;
    return tab;
}
