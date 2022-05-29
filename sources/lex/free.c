/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** free_tokens
*/

#include "lex.h"

#include <stdlib.h>

void free_token_arr(struct lex_token *tokens, int count)
{
    if (tokens == NULL)
        return;
    for (int i = 0; i < count; i++) {
        free(tokens[i].word);
        free_token_arr(tokens[i].children.array, tokens[i].children.size);
    }
    free(tokens);
}

void free_tokens(struct lex_token **_tokens)
{
    struct lex_token *tokens = *_tokens;

    if (tokens == NULL)
        return;
    for (int i = 0; tokens[i].word; i++) {
        free(tokens[i].word);
        free_token_arr(tokens[i].children.array, tokens[i].children.size);
    }
    free(tokens);
}

void free_token_simple(struct lex_dynarray *tokens)
{
    if (tokens == NULL)
        return;
    for (int i = 0; i < tokens->size; i++) {
        if (tokens->array[i].type != TOKEN_PARENTHESES
            && tokens->array[i].type != TOKEN_REDIRECT)
            free(tokens->array[i].word);
    }
    free(tokens->array);
}
