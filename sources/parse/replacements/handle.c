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

static void handle_word(
    struct lex_token const *token, struct lex_dynarray *dest)
{
    char *arg = token->word;
    struct lex_token result = *token;

    if (token->type == TOKEN_WORD
        && arg[0] == '~' && (result.word = my_getenv("HOME="))) {
        result.word = my_concat(2, result.word, arg + 1);
        free(arg);
    } else {
        result.word = my_strdup(result.word);
    }
    dynarray_append(dest, &result);
}

static void handle_escape(
    struct lex_token const *token, struct lex_dynarray *dest)
{
    char *tmp = my_strdup(token->word);
    struct lex_token result = *token;

    if (result.type == TOKEN_SGL_QUOTE)
        tmp[my_strlen(tmp) - 1] = '\0';
    result.type = TOKEN_WORD;
    result.word = my_strdup(tmp + 1);
    free(tmp);
    dynarray_append(dest, &result);
}

static int handle_one(
    struct lex_token const *token, int *laststatus, struct tab_var *tab,
    struct lex_dynarray *result)
{
    switch (token->type) {
    case TOKEN_WORD:
    case TOKEN_SPACE:
        return handle_word(token, result), 0;
    case TOKEN_ESCAPED:
    case TOKEN_SGL_QUOTE:
        return handle_escape(token, result), 0;
    case TOKEN_VAR:
        return handle_variable_replacements(token, laststatus, tab, result), 0;
    case TOKEN_PARENTHESES:
    case TOKEN_REDIRECT:
    case TOKEN_DBL_QUOTE:
        return dynarray_append(result, token), 0;
    }
    return 0;
}

int handle_replacements(struct lex_dynarray *result, struct lex_token *tokens,
    int *laststatus, struct tab_var *tab)
{
    int end = find_inst_end(tokens);

    for (int i = 0; i < end; i++) {
        if (handle_one(&tokens[i], laststatus, tab, result))
            return 1;
    }
    dynarray_append(result, &(struct lex_token) {0});
    return 0;
}
