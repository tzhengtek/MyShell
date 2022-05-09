/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** builtins
*/

#include "builtins.h"
#include "mysh.h"
#include "my.h"

#include <stdlib.h>

int builtin_exit(struct process *process)
{
    char **args = process->words;
    int code;

    if (!args[1]) {
        if (process->background)
            return 0;
        exit(0);
    }
    code = my_getnbr(args[1]);
    if (args[2] || (!code && args[1][0] != '0'))
        return my_puterr("exit: Expression Syntax.\n"), 1;
    if (process->background)
        return code;
    exit(code);
}
