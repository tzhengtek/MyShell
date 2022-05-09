/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** cd builtin
*/

#include "builtins.h"
#include "my.h"
#include "mysh.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int update_cwd(char *dest, char *argval)
{
    char *cwd = getcwd(NULL, 0);

    if (chdir(dest)) {
        if (argval)
            my_perror(argval);
        else
            my_puterr("cd: Can't change to home directory.");
        free(cwd);
        return 1;
    } else {
        my_setenv("OLDPWD=", cwd);
        free(cwd);
        cwd = getcwd(NULL, 0);
        my_setenv("PWD=", cwd);
        free(cwd);
        return 0;
    }
}

int builtin_cd(struct process *process)
{
    char **args = process->words;
    char *dest = args[1];

    if (args[1] == NULL) {
        dest = my_getenv("HOME=");
        if (!dest)
            return my_puterr("cd: No home directory.\n"), 1;
    } else if (args[2] != NULL) {
        return my_puterr("cd: Too many arguments.\n"), 1;
    }
    if (args[1] && !my_strcmp(args[1], "-"))
        dest = my_getenv("OLDPWD=");
    return update_cwd(dest, args[1]);
}
