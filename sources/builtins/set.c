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
    int index = 0;

    if (tab.size == 0)
        return -1;
    for (; name[index] != '=' && name[index] != '\0'; index++);
    for (int i = 0; i < tab.size; i++) {
        if (!strncmp(tab.vars[i].name, name, index))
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

void display_local_variable(struct tab_var tab)
{
    if (tab.size == 0)
        return;
    for (int i = 0; i < tab.size; i++)
        printf("%s\t%s\n", tab.vars[i].name, tab.vars[i].value);
}

static int define_value(char *var, struct tab_var *tab)
{
    int defined_index = 0;
    int eq_index = 0;

    defined_index = is_defined(var, *tab);
    for (; var[eq_index] != '=' && var[eq_index] != '\0'; eq_index++);
    if (var[eq_index] != '\0') {
        var[eq_index] = '\0';
        eq_index++;
    }
    if (defined_index == -1) {
        tab->vars = realloc(tab->vars, sizeof(struct loc_var[tab->size + 1]));
        tab->vars[tab->size] =
            ((struct loc_var) { strdup(var), strdup(var + eq_index) });
        return 1;
    } else {
        free(tab->vars[defined_index].value);
        tab->vars[defined_index].value = strdup(var + eq_index);
        return 0;
    }
}

int builtin_set_variable(struct process *process)
{
    char **args = process->words;

    if (!args[1]) {
        display_local_variable(*process->tab);
        return 0;
    }
    for (int i = 1; args[i] != NULL; i++) {
        if (!my_char_is_upper(args[i][0]) && !my_char_is_lower(args[i][0])
            && args[i][0] != '_') {
            my_puterr("set: Variable must begin with a letter.\n");
            return 1;
        }
        if (define_value(args[i], process->tab))
            process->tab->size++;
    }
    return 0;
}
