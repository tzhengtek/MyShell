/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** tokens to args
*/

#include "lex.h"

#include <stdlib.h>

char **get_args_from_tokens(struct lex_token *tokens, int end)
{
    int count = 0;
    char **words;

    for (int i = 0; i < end; i++) {
        if (tokens[i].type == TOKEN_WORD)
            count++;
    }
    words = malloc(sizeof(char *) * (count + 1));
    count = 0;
    for (int i = 0; i < end; i++) {
        if (tokens[i].type == TOKEN_WORD)
            words[count++] = tokens[i].word;
    }
    words[count] = NULL;
    return words;
}
