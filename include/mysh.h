/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** header
*/

#pragma once

#include <stdbool.h>
#include <stdio.h>
#include "history.h"

extern char **environ;

struct loc_var {
    char *name;
    char *value;
};

struct tab_var {
    struct loc_var *vars;
    int size;
};

struct process {
    char **words;
    int stdin;
    int stdout;
    int pipe[2];
    bool background;
    struct tab_var *tab;
};

struct lex_token;

void print_status(int status);
void my_perror(char *prefix);

void exec(struct process *args, int *laststatus);

/// key must end with =
char *my_getenv(char *key);

/// key must end with =
void my_setenv(char *key, char *value);

char *get_path(char *pathname);

char *my_getvar(const char *name, struct tab_var tab);

void display_local_variable(struct tab_var tab);
int is_defined(const char *name, struct tab_var tab);

int find_inst_end(struct lex_token *tokens);
void skip_command(struct lex_token *token, int *end, int *laststatus);

bool mainloop(int *laststatus, struct tab_var *tab, struct stock *stock);
void read_config_file(
    struct tab_var *tab, int *laststatus, struct stock *stock);
bool isatty_advanced(int fd, bool init);
