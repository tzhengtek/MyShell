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
    struct lex_token const *token, int *laststatus, struct tables *tabs,
    struct lex_dynarray *result)
{
    switch (token->type) {
    case TOKEN_HISTORY:
        return handle_history(token, laststatus, tabs, result);
    case TOKEN_WORD:
    case TOKEN_SPACE:
        return handle_word(token, result);
    case TOKEN_ESCAPED:
    case TOKEN_SGL_QUOTE:
        return handle_escape(token, result);
    case TOKEN_VAR:
        return handle_variable_replacements
            (token, laststatus, &tabs->vars, result);
    case TOKEN_DBL_QUOTE:
        return handle_quotes(token, laststatus, tabs, result);
    case TOKEN_BACKTICK:
        return handle_backtick(token, laststatus, tabs, result);
    case TOKEN_PARENTHESES:
    case TOKEN_REDIRECT:
        dynarray_append(result, token);
    }
    return 0;
}

void check_redirect(struct lex_token token, bool *redirect)
{
    if (token.type == TOKEN_REDIRECT)
        *redirect = true;
    if (token.type == TOKEN_SPACE && *redirect)
        *redirect = false;
}

int handle_replacements(struct lex_dynarray *result, struct lex_token *tokens,
    int *laststatus, struct tables *tabs)
{
    int end = find_inst_end(tokens);
    bool first_word = true;
    bool redirect = false;
    int ret = -1;

    for (int i = 0; i < end; i++) {
        if (tokens[i].type == TOKEN_WORD && first_word && !redirect) {
            ret = handle_alias(tokens[i], laststatus, tabs, result);
            first_word = false;
        }
        check_redirect(tokens[i], &redirect);
        if (ret == 0) {
            ret = -1;
            continue;
        }
        if (ret == 1 || handle_one(&tokens[i], laststatus, tabs, result))
            return 1;
    }
    dynarray_append(result, &tokens[end]);
    result->size--;
    return 0;
}
