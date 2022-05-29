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
struct lex_token;

struct loc_var {
    char *name;
    char *value;
    bool read_only;
};

struct tab_var {
    struct loc_var *vars;
    int size;
    struct stock stock;
};

struct process {
    /// The argv for this process, or NULL for special builtins
    char **words;
    /// The stdin fd before the process was stored, for restoring it
    int stdin;
    /// The stdout fd before the process was stored, for restoring it
    int stdout;
    /// The pipe this process is writing into
    int pipe[2];
    /// True if this process is launched in the background
    /// Currently only happen for pipes, so it is assumed to be
    bool background;
    /// The useable local variables
    struct tab_var *tab;
    /// The token array for this process
    /// Special builtins may use it instead of `words`
    struct lex_token *tokens;
};

void print_status(int status);
void my_perror(char *prefix);

void exec(struct process *args, int *laststatus);

/// key must end with =
char *my_getenv(char *key);

/// key must end with =
void my_setenv(char *key, char *value);

char *get_path(char *pathname);

char *my_getvar(const char *name, struct tab_var tab);

void display_local_variable(struct tab_var tab, bool only_read_only);
int is_defined(const char *name, struct tab_var tab);
int find_value_start(char *var);
char *get_var_and_value(char **args, int *i);
bool increase_size(char *var, struct tab_var *tab, bool read, char *builtin);
bool check_num_error(char *var, int index, int *value);

int find_inst_end(struct lex_token *tokens);
void skip_command(struct lex_token *token, int *end, int *laststatus);

bool mainloop(int *laststatus, struct tab_var *tab);
void read_config_file(struct tab_var *tab, int *laststatus);
bool isatty_advanced(int fd, bool init);
