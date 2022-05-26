/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** special_case
*/

#include <ncurses.h>

#include "my.h"
#include "get_user_input.h"

static int command_left(int *len)
{
    int cursor_pos = get_cursor_pos_x();

    while (cursor_pos != 4) {
        printf("\033[1D");
        cursor_pos--;
    }
    (*len) = 0;
    return 0;
}

static int command_right(const char *line, int *len)
{
    int cursor_pos = get_cursor_pos_x();

    while (cursor_pos != (4 + my_strlen(line))) {
        printf("\033[1C");
        cursor_pos++;
    }
    *len = my_strlen(line);
    return 0;
}

int special_case(char c, char *line, int *len)
{
    if (c == 1)
        return command_left(len);
    if (c == 5)
        return command_right(line, len);
    if (c == 127)
        return delete_char(line, len);
    if (c == 033)
        return move_cursor(line, len);
    if (c == EOF)
        return 1;
    if (c == 13) {
        printf("\n");
        return 2;
    }
    return 3;
}
