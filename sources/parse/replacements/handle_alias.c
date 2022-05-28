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

int len_array(void *array)
{
    char **cast = (char **)array;
    int len = 0;

    while (cast[len] != NULL)
        len++;
    return len;
}

char *get_command(struct lex_token **replace)
{
    char *command = NULL;
    int id = 0;

    if ((*replace)[0].type == TOKEN_WORD) {
        command = strdup((*replace)[0].word);
    } else {
        if ((*replace)[0].type == TOKEN_REDIRECT)
            id = 2;
        for (; (*replace)[id].word != NULL &&
                (*replace)[id].type != TOKEN_WORD; id++);
        command = strdup((*replace)[id].word);
    }
    return command;
}

int len_tokens(struct lex_token *tokens)
{
    int len = 0;

    while (tokens[len].word != NULL)
        len++;
    return len;
}

void append_word(char *word, char ***done)
{
    char **list = *done;
    int len = len_array(list);

    list = realloc(list, sizeof(char *) * (len + 2));
    list[len] = strdup(word);
    list[len + 1] = NULL;
    *done = list;
}

bool is_alias_done(char *word, char **done)
{
    for (int i = 0; done[i] != NULL; i++) {
        if (strcmp(word, done[i]) == 0)
            return true;
    }
    return false;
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
        for (int j = len_tokens(*tokens); j > id + i; j--) {
            (*tokens)[j + 1] = (*tokens)[j];
        }
        (*tokens)[id + i].word = strdup((*insert)[i].word);
        (*tokens)[id + i].type = (*insert)[i].type;
    }
    free_tokens(insert);
}

void insert_alias(char **word, struct alias alias, struct lex_token **replace)
{
    struct lex_token *tmp = lex_line(alias.alias);
    int id = 0;

    if (*replace == NULL) {
        *replace = tmp;
        return;
    } else {
        for (id = 0; (*replace)[id].word != NULL &&
                    strcmp((*replace)[id].word, *word) != 0; id++);
        insert_in_lex(replace, &tmp, id);
    }
}

int get_alias(char **word, struct tab_alias *aliases,
    char ***done, struct lex_token **replace)
{
    int id = is_an_alias(*word, aliases);
    char **list = *done;

    if (id == -1)
        return 0;
    if (is_alias_done(*word, list) && list[0] != NULL &&
        strcmp(*word, list[len_array(list) - 1]) != 0) {
        my_puterr("Alias loop.\n");
        return 1;
    }
    if (list[0] != NULL && strcmp(*word, list[len_array(list) - 1]) == 0)
        return 0;
    insert_alias(word, aliases->aliases[id], replace);
    append_word(aliases->aliases[id].name, &list);
    *done = list;
    free(*word);
    *word = get_command(replace);
    return get_alias(word, aliases, done, replace);
}

int append_alias_dynarray(struct lex_token *replace, struct tables *tabs,
    int *laststatus, struct lex_dynarray *result)
{
    for (int i = 0; replace[i].word != NULL; i++)
        if (handle_one(&replace[i], laststatus, tabs, result)) {
            *laststatus = 1;
            return 1;
        }
    return 0;
}

void free_handle_alias(char *word, char **done, struct lex_token *replace)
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
