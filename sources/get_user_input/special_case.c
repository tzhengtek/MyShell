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
        printf(T_GO_LEFT);
        cursor_pos--;
    }
    (*len) = 0;
    return CASE_CONTINUE;
}

static int command_right(const char *line, int *len)
{
    int cursor_pos = get_cursor_pos_x();

    while (cursor_pos != (4 + my_strlen(line))) {
        printf(T_GO_RIGHT);
        cursor_pos++;
    }
    *len = my_strlen(line);
    return CASE_CONTINUE;
}

int special_case(char c, char *line, int *len)
{
    if (c == MY_KEY_COMMAND_LEFT)
        return command_left(len);
    if (c == MY_KEY_COMMAND_RIGHT)
        return command_right(line, len);
    if (c == MY_KEY_DELETE)
        return delete_char(line, len);
    if (c == MY_KEY_ESC)
        return move_cursor(line, len);
    if (c == EOF)
        return CASE_END;
    if (c == MY_KEY_ENTER) {
        printf("\n");
        return CASE_STOP;
    }
    return CASE_SUCCESS;
}
