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

void read_config_file(struct tab_var *tab, int *laststatus)
{
    FILE *file = fopen(".42shrc", "r");

    if (file == NULL)
        return;
    while(mainloop(laststatus, tab, file));
    fclose(file);
}
