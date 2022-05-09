/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** fd
*/

#include "lex.h"
#include <unistd.h>

void move_fd(int from, int to)
{
    dup2(from, to);
    close(from);
}

int move_fd_with_copy(int from, int to)
{
    int copy = dup(to);

    move_fd(from, to);
    return copy;
}

void restore_redirected(int stdout, int stdin)
{
    if (stdout >= 0)
        move_fd(stdout, 1);
    if (stdin >= 0)
        move_fd(stdin, 0);
}
