/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** unset
*/

#include <stdlib.h>
#include <stdio.h>
#include "mysh.h"

static void move_tab(struct tab_var *tab, int index)
{
    int i = index;

    for (; i < tab->size - 1; i++) {
        tab->vars[i].name = tab->vars[i + 1].name;
        tab->vars[i].value = tab->vars[i + 1].value;
    }
    tab->size--;
}

int builtin_unset_variable(struct process *process)
{
    char **args = process->words;
    int index = 0;

    if (!args[1]) {
        dprintf(2, "unset: Too few arguments.\n");
        return 1;
    }
    for (int i = 1; args[i] != NULL; i++) {
        index = is_defined(args[i], *process->tab);
        if (index == -1)
            continue;
        free(process->tab->vars[index].name);
        free(process->tab->vars[index].value);
        move_tab(process->tab, index);
    }
    return 0;
}
