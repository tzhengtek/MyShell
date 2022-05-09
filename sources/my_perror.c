/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** exit statuses
*/

#include "my.h"

#include <string.h>
#include <errno.h>

void my_perror(char *prefix)
{
    my_puterr(prefix);
    my_puterr(": ");
    if (errno == ENOEXEC)
        my_puterr("Exec format error. Wrong Architecture");
    else
        my_puterr(strerror(errno));
    my_puterr(".\n");
}
