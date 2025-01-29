/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** task02
*/

#ifndef MY_H_
    #define MY_H_
    #include <stdbool.h>

bool parse_suoders(const char *username);
char **my_str_to_word_array(char const *str, char *separ);
int my_strlen(char const *str);
char *my_strncpy(char *dest, char const *src, int n);
int authenticate_user(const char *username);
char **my_str_to_word_array_sudo(const char *str, char *sep);
void my_exec(char *command, char **args);
char *get_user(char **env);
char *handle_flags(int ac, char **av, char **env);

#endif /* MY_H_ */
