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

extern FILE *fd_history;

struct history {
    char *line_history;
    int number;
    char *command;
};

struct stock {
    struct history *history;
    /// the size of the array
    int index;
    /// the number of the next command
    int number;
    /// how many commands were already in the history file when started
    int start;
};

char *write_history_parameter(char *line, struct stock *stock);

void get_history(struct stock *stock);
void history_command(struct stock *stock, char *line);
void write_free_close_history(struct stock stock);

char *print_history(char *line, struct stock *stock);
void create_time_value(int hour, int min, char *time);
