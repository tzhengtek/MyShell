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

static void handle_variable_replacements(char **arg, int *laststatus)
{
    char *result;
    char *tmp;

    if (arg[0][1] == '?') {
        result = malloc(sizeof(char) * 4);
        sprintf(result, "%d", *laststatus);
        free(*arg);
        *arg = result;
    } else if ((result = my_getenv(arg[0] + 1))) {
        tmp = my_strdup(result + 1);
        free(*arg);
        *arg = tmp;
    }
}

static void handle_replacement(char **arg)
{
    char *result;
    char *tmp;

    if (arg[0][0] == '~' && (result = my_getenv("HOME="))) {
        result = my_concat(2, result, *arg + 1);
        free(*arg);
        *arg = result;
    }
}

void handle_replacements(struct lex_token *tokens, int *laststatus)
{
    for (int i = 0; tokens[i].word; i++) {
        if (tokens[i].type == TOKEN_WORD)
            handle_replacement(&tokens[i].word);
        if (tokens[i].type == TOKEN_VAR) {
            handle_variable_replacements(&tokens[i].word, laststatus);
            tokens[i].type = TOKEN_WORD;
        }
    }
}
