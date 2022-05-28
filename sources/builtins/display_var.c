/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** display_var
*/

#include "mysh.h"

void display_local_variable(struct tab_var tab)
{
    if (tab.size == 0)
        return;
    for (int i = 0; i < tab.size; i++)
        printf("%s\t%s\n", tab.vars[i].name, tab.vars[i].value);
}
