/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** alias builtin
*/

#include "mysh.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

static int is_an_alias(char *word, struct tab_alias *aliases)
{
    if (aliases->aliases == NULL)
        return -1;
    for (int i = 0; aliases->aliases[i].name != NULL; i++) {
        if (strcmp(word, aliases->aliases[i].name) == 0)
            return i;
    }
    return -1;
}

static char *get_alias(char **alias)
{
    int len = 0;
    char *res = NULL;

    for (int i = 0; alias[i] != NULL; i++)
        len += strlen(alias[i]) + 1;
    res = malloc(sizeof(char) * len);
    strcpy(res, alias[0]);
    for (int i = 1; alias[i] != NULL; i++) {
        strcat(res, " ");
        strcat(res, alias[i]);
    }
    return res;
}

static void append_alias(struct tab_alias **aliases, char *name, char *alias)
{
    int id = is_an_alias(name, *aliases);

    if (id != -1) {
        free((*aliases)->aliases[id].alias);
        (*aliases)->aliases[id].alias = strdup(alias);
    } else {
        (*aliases)->aliases = realloc((*aliases)->aliases,
                            sizeof(struct alias) * ((*aliases)->size + 2));
        (*aliases)->aliases[(*aliases)->size].name = strdup(name);
        (*aliases)->aliases[(*aliases)->size].alias = strdup(alias);
        (*aliases)->aliases[(*aliases)->size + 1].name = NULL;
        (*aliases)->aliases[(*aliases)->size + 1].alias = NULL;
        (*aliases)->size = (*aliases)->size + 1;
    }
}

static void sort_aliases(struct tab_alias **aliases)
{
    int size = (*aliases)->size;
    int j = 0;
    struct alias cur;

    if ((*aliases)->aliases[0].name == NULL)
        return;
    for (int i = 1; i < size; i++) {
        cur = (*aliases)->aliases[i];
        for (j = i; j > 0 &&
                    strcmp((*aliases)->aliases[j - 1].name, cur.name) > 0; j--)
            (*aliases)->aliases[j] = (*aliases)->aliases[j - 1];
        (*aliases)->aliases[j] = cur;
    }
}

int builtin_alias(struct process *process)
{
    struct alias *aliases = process->aliases->aliases;
    char **args = process->words;
    char *alias = NULL;
    int id = 0;

    if (args[1] == NULL)
        return print_aliases(process->aliases);
    if (args[2] == NULL) {
        id = is_an_alias(args[1], process->aliases);
        if (id != -1)
            printf("%s\t%s\n", aliases[id].name, aliases[id].alias);
        return 0;
    }
    alias = get_alias(&args[2]);
    append_alias(&process->aliases, args[1], alias);
    sort_aliases(&process->aliases);
    free(alias);
    return 0;
}
