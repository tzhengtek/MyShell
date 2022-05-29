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

int handle_one(
    struct lex_token const *token, int *laststatus, struct tab_var *tab,
    struct lex_dynarray *result)
{
    switch (token->type) {
    case TOKEN_HISTORY:
        return handle_history(token, laststatus, tab, result);
    case TOKEN_WORD:
    case TOKEN_SPACE:
        return handle_word(token, result);
    case TOKEN_ESCAPED:
    case TOKEN_SGL_QUOTE:
        return handle_escape(token, result);
    case TOKEN_VAR:
        return handle_variable_replacements(token, laststatus, tab, result);
    case TOKEN_DBL_QUOTE:
        return handle_quotes(token, laststatus, tab, result);
    case TOKEN_BACKTICK:
        return handle_backtick(token, laststatus, tab, result);
    case TOKEN_PARENTHESES:
    case TOKEN_REDIRECT:
        dynarray_append(result, token);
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
    dynarray_append(result, &tokens[end]);
    result->size--;
    return 0;
}
