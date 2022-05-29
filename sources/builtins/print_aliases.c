/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** print aliases
*/

#include "mysh.h"

#include <stdio.h>

int print_aliases(struct tab_alias *aliases)
{
    if (aliases->aliases == NULL)
        return 0;
    for (int i = 0; aliases->aliases[i].name != NULL; i++)
        printf("%s\t%s\n",
                aliases->aliases[i].name, aliases->aliases[i].alias);
    return 0;
}
