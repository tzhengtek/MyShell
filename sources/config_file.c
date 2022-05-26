/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** config_file
*/

#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "mysh.h"

bool isatty_advanced(int fd, bool init)
{
    static long stdin_stock = 0;

    if (init)
        stdin_stock = (long) stdin;
    else if (isatty(fd) && (long) stdin == stdin_stock)
        return true;
    return false;
}

void read_config_file(struct tab_var *tab, int *laststatus)
{
    FILE *file = fopen(".42shrc", "r");
    FILE *true_stdin = stdin;

    isatty_advanced(0, true);
    stdin = file;
    if (file == NULL)
        return;
    while(mainloop(laststatus, tab));
    stdin = true_stdin;
    fclose(file);
}
