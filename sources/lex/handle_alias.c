/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** handle alias
*/

#include "mysh.h"
#include "lex.h"
#include "my.h"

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

bool is_in_list(char c, char *list)
{
    for (int i = 0; list[i] != '\0'; i++) {
        if (list[i] == c)
            return true;
    }
    return false;
}

char *get_command(char *alias, char *separators)
{
    int len = 0;
    char *cmd = NULL;

    for (len = 0; alias[len] != '\0'; len++) {
        if (is_in_list(alias[len], separators))
            break;
    }
    cmd = malloc(sizeof(char) * (len + 1));
    for (int i = 0; alias[i] != '\0'; i++) {
        if (is_in_list(alias[i], separators))
            break;
        cmd[i] = alias[i];
    }
    cmd[len] = '\0';
    return cmd;
}

char ***append_word(char *word, char **array, char ***ptr)
{
    int len = len_array(array);

    array = realloc(array, sizeof(char *) * (len + 2));
    array[len] = strdup(word);
    array[len + 1] = NULL;
    *ptr = array;
    return ptr;
}

bool is_alias_done(char *word, char **done)
{
    for (int i = 0; done[i] != NULL; i++) {
        if (strcmp(word, done[i]) == 0)
            return true;
    }
    return false;
}

int get_alias(char **word, struct tab_alias *aliases,
    char ***done, char **replace)
{
    int id = is_an_alias(*word, aliases);

    if (id == -1)
        return 0;
    if (is_alias_done(*word, *done) && *done[0] != NULL &&
        strcmp(*word, *done[len_array(*done) - 1]) != 0)
        return 1;
    if (*done[0] != NULL && strcmp(*word, *done[len_array(*done) - 1]) == 0)
        return 0;
    if (*replace != NULL)
        free(*replace);
    *replace = strdup(aliases->aliases[id].alias);
    done = append_word(aliases->aliases[id].name, *done, done);
    free(*word);
    *word = get_command(*replace, " <>|;\t&\\\n");
    return get_alias(word, aliases, done, replace);
}

int id_first_word(struct lex_token *tokens)
{
    int id = 0;

    for (id = 0; tokens[id].word != NULL &&
                tokens[id].type != TOKEN_SINOP; id++) {
        if (tokens[id].type == TOKEN_WORD)
            return id;
    }
    return -1;
}

int len_tokens(struct lex_token *tokens)
{
    int len = 0;

    while (tokens[len].word != NULL)
        len++;
    return len;
}

void insert_in_lex(struct lex_token **tokens, char *replace, int id)
{
    // struct lex_token *tmp = lex_line(replace);

    // *tokens = realloc(*tokens, sizeof(struct lex_token) *
    //                 (len_tokens(*tokens) + len_tokens(tmp) + 1));
    // free((*tokens)[id].word);
    // (*tokens)[id].word = strdup(tmp[0].word);
    // (*tokens)[id].type = tmp[0].type;
    // for (int i = 1; tmp[i].word != NULL; i++) {
    //     for (int j = len_tokens(*tokens); j > id + i; j--) {
    //         (*tokens)[j + 1] = (*tokens)[j];
    //     }
    //     (*tokens)[id + i].word = strdup(tmp[i].word);
    //     (*tokens)[id + i].type = tmp[i].type;
    // }
    // free_tokens(&tmp);
    free((*tokens)[id].word);
    (*tokens)[id].word = strdup(replace);
    free(replace);
}

int replace_alias(struct lex_token *tokens, int *laststatus,
    struct tab_alias *aliases)
{
    int id = id_first_word(tokens);
    char *replace = NULL;
    char **done = NULL;
    char *word = NULL;

    if (id == -1)
        return 0;
    if (is_an_alias(tokens[id].word, aliases) == -1)
        return 0;
    done = malloc(sizeof(char *));
    done[0] = NULL;
    word = strdup(tokens[id].word);
    if (get_alias(&word, aliases, &done, &replace) == 1) {
        *laststatus = 1;
        return 1;
    }
    free_array(done);
    insert_in_lex(&tokens, replace, id);
    free(word);
    return 0;
}
