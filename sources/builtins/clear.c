/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** clear builtin
*/

#include "builtins.h"
#include "my.h"
#include "mysh.h"

int builtin_clear(struct process *process)
{
    (void) process;
    my_putstr("\e[1;1H\e[2J");
    return 0;
}
