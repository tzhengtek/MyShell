/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** execute commands
*/

#include "builtins_list.h"
#include "my.h"
#include "mysh.h"
#include "parse.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static __attribute__((noreturn)) void exec_impl(char *path, char **args)
{
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
    execve(path, args, environ);
    my_perror(path);
    exit(1);
}

int exec_bin(struct process *process)
{
    char **args = process->words;
    pid_t child_pid;
    int status;
    char *path = get_path(args[0]);

    if (!path) {
        my_puterr(args[0]);
        my_puterr(": Command not found.\n");
        return 1;
    }
    child_pid = fork();
    if (!child_pid)
        exec_impl(path, args);
    free(path);
    if (process->background)
        return 0;
    waitpid(child_pid, &status, 0);
    print_status(status);
    return WIFSIGNALED(status) ? 128 + WTERMSIG(status) : WEXITSTATUS(status);
}

int builtin_exec(struct process *process)
{
    char **args = process->words;
    char *path;

    if (args[1] == NULL) {
        my_puterr("exec: Too few arguments.\n");
        return 1;
    }
    path = get_path(args[1]);
    if (!path) {
        my_puterr(args[1]);
        my_puterr(": Command not found.\n");
        return 1;
    }
    exec_impl(path, args + 1);
    free(path);
}

void exec(struct process *process, int *laststatus)
{
    if (process->words[0] == NULL)
        return;
    for (unsigned int i = 0; i < sizeof(BUILTINS) / sizeof(BUILTINS[0]); i++) {
        if (!my_strcmp(process->words[0], BUILTINS[i].name)) {
            *laststatus = BUILTINS[i].func(process);
            return;
        }
    }
    *laststatus = exec_bin(process);
}
