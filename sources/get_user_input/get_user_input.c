/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <ncurses.h>
#include <termios.h>
#include <unistd.h>

#include "my.h"
#include "get_user_input.h"

int get_user_input(char **line)
{
    char c;
    int len = 0;
    int status;

    my_putstr("$> ");
    while (1) {
        c = getchar();
        status = special_case(c, *line, &len);
        if (status == 0)
            continue;
        if (status == 1)
            return 1;
        if (status == 2)
            break;
        inset_char(line, &len, c);
    }
    return 0;
}
