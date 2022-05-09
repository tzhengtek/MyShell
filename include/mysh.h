/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** header
*/

#pragma once

#include <stdbool.h>

extern char **environ;

struct process {
    char **words;
    int stdin;
    int stdout;
    int pipe[2];
    bool background;
};

void print_status(int status);
void my_perror(char *prefix);

void exec(struct process *args, int *laststatus);

/// key must end with =
char *my_getenv(char *key);

/// key must end with =
void my_setenv(char *key, char *value);

char *get_path(char *pathname);
