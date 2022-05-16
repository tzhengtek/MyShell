/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** builtin env
*/

#include "builtins.h"
#include "my.h"
#include "mysh.h"

#include <stdlib.h>

static int check_varname(char *name)
{
    if (!my_char_is_upper(name[0]) && !my_char_is_lower(name[0])
        && name[0] != '_') {
        my_puterr("setenv: Variable must begin with a letter.\n");
        return 1;
    }
    for (int i = 0; name[i]; i++) {
        if (!my_char_is_lower(name[i]) && !my_char_is_upper(name[i])
            && !('0' <= name[i] && name[i] <= '9') && name[i] != '_') {
            my_puterr("setenv: "
                "Variable name must contain alphanumeric characters.\n");
            return 1;
        }
    }
    return 0;
}

int builtin_env(struct process *process)
{
    (void) process;
    int i;

    for (i = 0; environ[i]; i++) {
        my_printf("%s\n", environ[i]);
    }
    return 0;
}

int builtin_setenv(struct process *process)
{
    char **args = process->words;
    char *tmp;

    if (!args[1])
        return builtin_env(process);
    if (check_varname(args[1]))
        return 1;
    if (!args[2] || !args[3]) {
        tmp = my_concat(2, args[1], "=");
        my_setenv(tmp, args[2] ? args[2] : "");
        free(tmp);
        return 0;
    }
    my_puterr("setenv: Too many arguments.\n");
    return 1;
}

int builtin_unsetenv(struct process *process)
{
    char **args = process->words;
    int i;
    char *tmp;

    if (!args[1])
        return my_puterr("unsetenv: Too few arguments.\n"), 1;
    for (i = 1; args[i]; i++) {
        tmp = my_concat(2, args[i], "=");
        my_setenv(tmp, NULL);
        free(tmp);
    }
    return 0;
}
