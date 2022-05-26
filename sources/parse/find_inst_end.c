/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** find end of instruction
*/

#include "parse.h"
#include "lex.h"

#include <stdlib.h>

int find_inst_end(struct lex_token *tokens)
{
    int i = 0;

    while (!(tokens[i].word == NULL || tokens[i].type == TOKEN_SINOP))
        i++;
    return i;
}

bool is_token_arr_empty(struct lex_token *tokens, int end)
{
    for (int i = 0; i < end; i++) {
        if (tokens[i].type == TOKEN_WORD)
            return false;
    }
    return true;
}

struct lex_token *has_single_token(struct lex_token *tokens, int end)
{
    struct lex_token *only = NULL;

    for (int i = 0; i < end; i++) {
        if (tokens[i].type == TOKEN_SPACE)
            continue;
        if (only)
            return NULL;
        only = &tokens[i];
    }
    return only;
}
