/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** handle alias
*/

#include "mysh.h"
#include "lex.h"
#include "my.h"
#include "replacements.h"

#include <stdlib.h>
#include <string.h>

static int len_tokens(struct lex_token *tokens)
{
    int len = 0;

    while (tokens[len].word != NULL)
        len++;
    return len;
}

void insert_in_lex(struct lex_token **tokens,
    struct lex_token **insert, int id)
{
    *tokens = realloc(*tokens, sizeof(struct lex_token) *
                    (len_tokens(*tokens) + len_tokens(*insert) + 1));
    free((*tokens)[id].word);
    (*tokens)[id].word = strdup((*insert)[0].word);
    (*tokens)[id].type = (*insert)[0].type;
    for (int i = 1; (*insert)[i].word != NULL; i++) {
        for (int j = len_tokens(*tokens); j >= id + i; j--) {
            (*tokens)[j + 1] = (*tokens)[j];
        }
        (*tokens)[id + i].word = strdup((*insert)[i].word);
        (*tokens)[id + i].type = (*insert)[i].type;
    }
    free_tokens(insert);
}

static int append_alias_dynarray(struct lex_token *replace,
    struct tables *tabs, int *laststatus, struct lex_dynarray *result)
{
    for (int i = 0; replace[i].word != NULL; i++)
        if (handle_one(&replace[i], laststatus, tabs, result)) {
            *laststatus = 1;
            return 1;
        }
    return 0;
}

static void free_handle_alias(char *word, char **done,
    struct lex_token *replace)
{
    if (word != NULL)
        free(word);
    free_array(done);
    if (replace != NULL)
        free_tokens(&replace);
}

int handle_alias(struct lex_token token, int *laststatus,
    struct tables *tabs, struct lex_dynarray *result)
{
    struct lex_token *replace = NULL;
    char **done = NULL;
    char *word = NULL;

    if (is_an_alias(token.word, &tabs->aliases) == -1)
        return 2;
    done = malloc(sizeof(char *));
    done[0] = NULL;
    word = strdup(token.word);
    if (get_alias(&word, &tabs->aliases, &done, &replace) == 1) {
        *laststatus = 1;
        free_handle_alias(word, done, replace);
        return 1;
    }
    if (append_alias_dynarray(replace, tabs, laststatus, result)) {
        free_handle_alias(word, done, replace);
        return 1;
    }
    free_handle_alias(word, done, replace);
    return 0;
}
