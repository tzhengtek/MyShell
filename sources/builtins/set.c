/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** set
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mysh.h"
#include "my.h"

int is_defined(const char *name, struct tab_var tab)
{
    if (tab.size == 0)
        return -1;
    for (int i = 0; i < tab.size; i++) {
        if (!strcmp(tab.vars[i].name, name))
            return i;
    }
    return -1;
}

char *my_getvar(const char *name, struct tab_var tab)
{
    int defined_index = is_defined(name, tab);

    if (defined_index == -1)
        return NULL;
    return tab.vars[defined_index].value;
}

static int define_value(char *var, struct tab_var *tab, bool read)
{
    int defined_index = 0;
    int eq_index = 0;

    for (; var[eq_index] != '=' && var[eq_index] != '\0'; eq_index++);
    if (var[eq_index] != '\0') {
        var[eq_index] = '\0';
        eq_index++;
    }
    defined_index = is_defined(var, *tab);
    if (defined_index == -1) {
        tab->vars = realloc(tab->vars, sizeof(struct loc_var[tab->size + 1]));
        tab->vars[tab->size] =
            ((struct loc_var) { strdup(var), strdup(var + eq_index), read });
        return 1;
    } else if (!tab->vars[defined_index].read_only) {
        free(tab->vars[defined_index].value);
        tab->vars[defined_index].value = strdup(var + eq_index);
    } else
        return dprintf(2, "set: $%s is read-only.\n", var);
    return 0;
}

static bool increase_size(char *var, struct tab_var *tab, bool read)
{
    int result = define_value(var, tab, read);

    if (result > 1)
        return true;
    if (result == 1)
        tab->size++;
    return false;
}

int builtin_set_variable(struct process *process)
{
    char **args = process->words;
    int start = 1;

    if (!args[1]) {
        display_local_variable(*process->tab);
        return 0;
    }
    if (!strcmp(args[1], "-r"))
        start++;
    for (int i = start; args[i] != NULL; i++) {
        if (!my_char_is_upper(args[i][0]) && !my_char_is_lower(args[i][0])
            && args[i][0] != '_') {
            my_puterr("set: Variable must begin with a letter.\n");
            return 1;
        }
        if (increase_size(args[i], process->tab, start != 1))
            return 1;
    }
    return 0;
}
