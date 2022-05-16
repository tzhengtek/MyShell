/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** replacements
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"

#include <stdlib.h>
#include <stdio.h>

static int handle_builtin_variable(char **arg, int *laststatus)
{
    char *result;

    if (arg[0][1] == '?') {
        result = malloc(sizeof(char[4]));
        sprintf(result, "%u", *laststatus & 0xff);
        free(*arg);
        *arg = result;
        return 1;
    }
    return 0;
}

static int handle_variable_replacements(char **arg, int *laststatus,
    struct loc_var **var)
{
    char *result;
    char *tmp;

    if (handle_builtin_variable(arg, laststatus))
        return 0;
    if ((result = my_getvar(arg[0] + 1, var))) {
        tmp = my_strdup(result + 1);
        free(*arg);
        *arg = tmp;
    } else if ((result = my_getenv(arg[0] + 1))) {
        tmp = my_strdup(result + 1);
        free(*arg);
        *arg = tmp;
    } else {
        dprintf(2, "%s: Undefined variable.\n", arg[0] + 1);
        *laststatus = 1;
        return 1;
    }
    return 0;
}

static void handle_replacement(char **arg)
{
    char *result;

    if (arg[0][0] == '~' && (result = my_getenv("HOME="))) {
        result = my_concat(2, result, *arg + 1);
        free(*arg);
        *arg = result;
    }
}

int handle_replacements(struct lex_token *tokens, int *laststatus,
struct loc_var **local_var)
{
    for (int i = 0; tokens[i].word; i++) {
        if (tokens[i].type == TOKEN_WORD)
            handle_replacement(&tokens[i].word);
        if (tokens[i].type == TOKEN_VAR) {
            if (handle_variable_replacements(&tokens[i].word, laststatus,
            local_var))
                return 1;
            tokens[i].type = TOKEN_WORD;
        }
    }
    return 0;
}
