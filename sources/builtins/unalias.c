/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** unalias
*/

#include "mysh.h"
#include "my.h"

#include <stdlib.h>

static void unalias(int id, struct tab_alias *tab)
{
    struct alias *aliases = tab->aliases;

    free(aliases[id].name);
    free(aliases[id].alias);
    for (int i = id; aliases[i].name != NULL; i++) {
        aliases[i] = aliases[i + 1];
        aliases[i + 1].name = NULL;
        aliases[i + 1].alias = NULL;
    }
    tab->size--;
}

int builtin_unalias(struct process *process)
{
    struct tab_alias *aliases = process->aliases;
    char **args = process->words;
    int id = 0;

    if (args[1] == NULL) {
        my_puterr("unalias: Too few arguments.\n");
        return 1;
    }
    for (int i = 1; args[i] != NULL; i++) {
        if ((id = is_an_alias(args[i], aliases)) != -1)
            unalias(id, aliases);
    }
    return 0;
}
