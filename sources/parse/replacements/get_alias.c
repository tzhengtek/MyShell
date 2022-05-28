/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** get alias
*/

#include "mysh.h"
#include "lex.h"
#include "my.h"
#include "replacements.h"

#include <stdlib.h>
#include <string.h>

static bool is_alias_done(char *word, char **done)
{
    for (int i = 0; done[i] != NULL; i++) {
        if (strcmp(word, done[i]) == 0)
            return true;
    }
    return false;
}

static char *get_command(struct lex_token **replace)
{
    char *command = NULL;
    int id = 0;

    if (*replace == NULL)
        return NULL;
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

static void append_word(char *word, char ***done)
{
    char **list = *done;
    int len = len_array(list);

    list = realloc(list, sizeof(char *) * (len + 2));
    list[len] = strdup(word);
    list[len + 1] = NULL;
    *done = list;
}

static void insert_alias(char **word, struct alias alias,
    struct lex_token **replace)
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
    if ((*word = get_command(replace)) == NULL)
        return 1;
    return get_alias(word, aliases, done, replace);
}
