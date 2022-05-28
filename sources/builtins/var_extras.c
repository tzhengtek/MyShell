/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** display_var
*/

#include "mysh.h"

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
