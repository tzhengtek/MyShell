/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** replacements
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"
#include "parse.h"
#include "replacements.h"

#include <stdlib.h>
#include <stdio.h>

static int handle_builtin_variable(char **arg, int *laststatus,
    enum lex_token_type *type)
{
    char *result;

    if (arg[0][1] == '?') {
        result = malloc(sizeof(char[4]));
        sprintf(result, "%u", *laststatus & 0xff);
        free(*arg);
        *arg = result;
        *type = TOKEN_WORD;
        return 1;
    }
    return 0;
}

static int handle_variable_replacements(char **arg, int *laststatus,
    struct tab_var tab, enum lex_token_type *type)
{
    char *result;
    char *dup_arg = my_concat(2, *arg, "=");
    char *tmp;

    if (handle_builtin_variable(arg, laststatus, type))
        return 0;
    if ((result = my_getvar(arg[0] + 1, tab)) ||
        (result = my_getenv(dup_arg + 1))) {
        tmp = my_strdup(result);
        free(*arg);
        *arg = tmp;
    } else {
        dprintf(2, "%s: Undefined variable.\n", arg[0] + 1);
        *laststatus = 1;
        free(dup_arg);
        return 1;
    }
    free(dup_arg);
    *type = TOKEN_WORD;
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

static void handle_escape(struct lex_token *token)
{
    char *tmp = token->word;

    if (token->type == TOKEN_SGL_QUOTE)
        tmp[my_strlen(tmp) - 1] = '\0';
    token->type = TOKEN_WORD;
    token->word = my_strdup(tmp + 1);
    free(tmp);
}

int handle_replacements(struct lex_token *tokens, int *laststatus,
    struct tab_var tab)
{
    int end = find_inst_end(tokens);

    for (int i = 0; i < end; i++)
        if (tokens[i].type == TOKEN_WORD)
            handle_replacement(&tokens[i].word);
    for (int i = 0; i < end; i++)
        if (tokens[i].type == TOKEN_ESCAPED
            || tokens[i].type == TOKEN_SGL_QUOTE)
            handle_escape(&tokens[i]);
    for (int i = 0; i < end; i++)
        if (tokens[i].type == TOKEN_VAR &&
            handle_variable_replacements(&tokens[i].word,
                laststatus, tab, &tokens[i].type))
            return 1;
    return 0;
}
