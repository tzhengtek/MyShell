/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** history
*/

#pragma once

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

#define ITOA(x) (x + '0')

extern FILE *fd_history;

struct history {
    int number;
    char *command;
};

struct stock {
    struct history *history;
    int index;
    int number;
};

char **str_to_array(char *str, char *separator);
char *epurstr(char *src);

void write_history_parameter(char *line, struct stock *stock);

void get_history(struct stock *stock);
char *history_command(struct stock *stock, char *line);
void free_close_history(struct stock stock);

/* history/utils.c */
char *my_memset_reverse(char *str, char c, int n);
char *my_strcat_malloc(char *dest, char const *src);
char *my_remalloc(char *final, char const *src);
