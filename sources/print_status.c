/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** print_status
*/

#include "mysh.h"
#include "my.h"

#include <signal.h>
#include <sys/wait.h>
#include <string.h>

static char *my_strsignal(int sig)
{
    switch (sig) {
    case SIGFPE:
        return "Floating exception";
    case SIGABRT:
        return "Abort";
    case SIGTRAP:
        return "Trace/BPT trap";
    case SIGUSR1:
        return "User signal 1";
    case SIGUSR2:
        return "User signal 2";
    case SIGSTKFLT:
        return "Stack limit exceeded";
    default:
        return strsignal(sig);
    }
}

void print_status(int status)
{
    if (!WIFSIGNALED(status))
        return;
    my_puterr(my_strsignal(WTERMSIG(status)));
    if (WCOREDUMP(status))
        my_puterr(" (core dumped)");
    my_puterr("\n");
}
