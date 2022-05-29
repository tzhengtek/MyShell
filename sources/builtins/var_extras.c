/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** display_var
*/

#include <stdlib.h>
#include <string.h>
#include "mysh.h"
#include "my.h"

void display_local_variable(struct tab_var tab, bool only_read_only)
{
    if (tab.size == 0)
        return;
    for (int i = 0; i < tab.size; i++)
        if (!only_read_only || (only_read_only && tab.vars[i].read_only))
            printf("%s\t%s\n", tab.vars[i].name, tab.vars[i].value);
}

int find_value_start(char *var)
{
    int eq_index = 0;

    for (; var[eq_index] != '=' && var[eq_index] != '\0'; eq_index++);
    if (var[eq_index] != '\0') {
        var[eq_index] = '\0';
        eq_index++;
    }
    return eq_index;
}

char *get_var_and_value(char **args, int *i)
{
    char *var = strdup(args[*i]);
    char *tmp;
    int eq_index = 0;

    for (; var[eq_index] != '=' && var[eq_index] != '\0'; eq_index++);
    if (var[eq_index] == '=')
        return var;
    if (args[*i + 1] && !strcmp(args[*i + 1], "=")) {
        tmp = var;
        if (args[*i + 2]) {
            var = my_concat(3, var, args[*i + 1], args[*i + 2]);
            *i += 2;
        } else {
            var = my_concat(2, var, args[*i + 1]);
            (*i)++;
        }
        free(tmp);
    }
    return var;
}
