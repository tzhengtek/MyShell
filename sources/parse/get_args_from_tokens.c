/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** tokens to args
*/

#include "parse.h"
#include "lex.h"
#include "my.h"

#include <stdlib.h>

static void append(char **word, bool next_new, struct lex_token *token)
{
    if (next_new) {
        *word = my_strdup(token->word);
    } else {
        *word = realloc(*word,
            my_strlen(*word) + my_strlen(token->word) + 1);
        my_strcat(*word, token->word);
    }
}

char **get_args_from_tokens(struct lex_token *tokens, int end)
{
    char **words = malloc(sizeof(char *[16]));
    int idx = -1;
    int capacity = 16;
    bool next_new = true;

    for (int i = 0; i < end; i++) {
        if (tokens[i].type != TOKEN_WORD) {
            next_new = true;
            continue;
        }
        idx += next_new;
        if (idx + 2 > capacity) {
            capacity *= 2;
            words = realloc(words, sizeof(char *[capacity]));
        }
        append(words + idx, next_new, tokens + i);
        next_new = false;
    }
    words[idx + 1] = NULL;
    return words;
}
