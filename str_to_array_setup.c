/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** str_to_array_setup.c
*/
#include <stdlib.h>
#include <stdio.h>

int is_alphanum_p(char c)
{
    if (c >= '0' && c <= '9' || c >= 'a' && c <= 'z'
        || c >= 'A' && c <= 'Z' || c == '.' || c == 39)
        return 1;
    else
        return 0;
}

int nb_count(char *str, char *separ, int i, int j)
{
    if (str[i] == separ[j])
        return 1;
    return 0;
}

int count_mot(char const *str, char *separ)
{
    int count = 1;

    for (int i = 0; str[i] != '\0'; i++)
        for(int j = 0; separ[j] != '\0'; j++)
            count += nb_count(str, separ, i, j);
    return count;
}

int len_mot(char const *str, int deb_mot)
{
    int len = 0;

    while (str[deb_mot] != '\0' && is_alphanum_p(str[deb_mot]) == 1) {
        len++;
        deb_mot++;
    }
    return len;
}

char *put_word(const char *str, int start, int len)
{
    char *mot = malloc(sizeof(char) * len + 1);

    for (int i = 0; i < len; i++)
        mot[i] = str[start + i];
    mot[len] = '\0';
    return mot;
}

char **my_str_to_world_array(char const *str, char *separ)
{
    int nb_mot = count_mot(str, separ);
    char **array;
    int i = 0;
    int i_mot = 0;
    int lmot = 0;

    array = malloc(sizeof(char *) * nb_mot + 1);
    while (str[i] != '\0') {
        if (is_alphanum_p(str[i]) == 1) {
            lmot = len_mot(str, i);
            array[i_mot] = put_word(str, i, lmot);
            i_mot++;
            i += lmot;
            lmot = 0;
        } else {
            i++;
        }
    }
    array[nb_mot] = NULL;
    return array;
}
