/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** handle alias
*/

#include "mysh.h"
#include "lex.h"

#include <stdlib.h>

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

int get_alias(char **word, struct tab_alias *aliases,
    char **done, char **replace)
{
    int id = is_an_alias(*word, aliases);

    if (id == -1)
        return 0;
    if (is_alias_done(*word, done) &&
        strcmp(*word, done[len_array(done) - 1]) != 0)
        return 1;
    if (strcmp(*word, done[len_array(done) - 1]) == 0)
        return 0;
    if (*replace != NULL)
        free(*replace);
    *replace = strdup(aliases->aliases[id].alias);
    append_word(aliases->aliases[id].name, done, &done);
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
    get_alias(&word, aliases, done, &replace);
}
