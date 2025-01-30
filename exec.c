/*
** EPITECH PROJECT, 2024
** B-PSU-100-LIL-1-1-mysudo-arthur.pierron
** File description:
** exec.c
*/

#include "my.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void my_exec(char *command, char **args)
{
    if (!command || !args) {
        fprintf(stderr, "my_sudo: Invalid command or arguments\n");
        exit(1);
    }
    execvp(command, args);
    fprintf(stderr, "my_sudo: %s: command not found\n", command);
    exit(1);
}
