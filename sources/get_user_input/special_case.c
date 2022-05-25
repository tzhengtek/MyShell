/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** special_case
*/

#include <ncurses.h>

#include "my.h"
#include "get_user_input.h"

void move_cursor(char *line, int *len)
{
    char n1 = getchar();
    char n2;

    if (n1 != '[')
        return;
    n2 = getchar();
    if (n2 == 'D') {
        if (*len == 0)
            return;
        (*len) -= 1;
        printf("\033[1D");
    }
    if (n2 == 'C') {
        if (line == NULL || *len == my_strlen(line))
            return;
        (*len) += 1;
        printf("\033[1C");
    }
}

int special_case(char c, char *line, int *len)
{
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
    return 0;
}
