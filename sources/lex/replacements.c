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

static void handle_replacement(char **arg)
{
    char *result;
    char *tmp;

    if (arg[0][0] == '~' && (result = my_getenv("HOME="))) {
        result = my_concat(2, result, *arg + 1);
        free(*arg);
        *arg = result;
    } else if (arg[0][0] == '$' && (result = my_getenv(arg[0] + 1))) {
        tmp = my_strdup(result + 1);
        free(*arg);
        *arg = tmp;
    }
}

void handle_replacements(struct lex_token *tokens)
{
    for (int i = 0; tokens[i].word; i++) {
        if (tokens[i].type == TOKEN_WORD)
            handle_replacement(&tokens[i].word);
    }
}
