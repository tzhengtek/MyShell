/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** special_case
*/

#include <ncurses.h>

#include "my.h"
#include "get_user_input.h"

int special_case(char c, char *line, int *len)
{
    if (c == 1) {
        int what = get_cursor_pos_x();
        while (what != 4) {
            printf("\033[1D");
            what--;
        }
        (*len) = 0;
        return 0;
    }
    if (c == 5) {
        int what = get_cursor_pos_x();
        while (what != 4 + my_strlen(line)) {
            printf("\033[1C");
            what++;
        }
        *len = my_strlen(line);
        return 0;
    }

    if (c == 127) {
        delete_char(line, len);
        return 0;
    }
    if (c == 033) {
        move_cursor(line, len);
        return 0;
    }
    if (c == EOF)
        return 1;
    if (c == 13) {
        printf("\n");
        return 2;
    }
    return 3;
}
