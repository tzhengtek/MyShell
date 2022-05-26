/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <stdio.h>

#include "my.h"

static int option_left(const char *line, int *len)
{
    if (*len == 0)
        return 0;
    printf("\033[1D");
    *len -= 1;
    while (*len != 0 && line[*len - 1] != ' ') {
        printf("\033[1D");
        *len -= 1;
    }
    return 0;
}

static int option_right(const char *line, int *len)
{
    int line_len = my_strlen(line);

    if (line_len == *len)
        return 0;
    printf("\033[1C");
    *len += 1;
    while (line[*len + 1] != ' ') {
        if (*len == line_len)
            return 0;
        printf("\033[1C");
        *len += 1;
    }
    printf("\033[1C");
    *len += 1;
    printf("\033[1C");
    *len += 1;
    return 0;
}

static int move_cursor_left(int *len)
{
    if (*len == 0)
        return 0;
    (*len) -= 1;
    printf("\033[1D");
    return 0;
}

static int move_cursor_right(const char *line, int *len)
{
    if (line == NULL || *len == my_strlen(line))
        return 0;
    (*len) += 1;
    printf("\033[1C");
    return 0;
}

int move_cursor(const char *line, int *len)
{
    char n1 = getchar();
    char n2;

    if (n1 == 'b')
        return option_left(line, len);
    if (n1 == 'f')
        return option_right(line, len);
    if (n1 != '[')
        return 0;
    n2 = getchar();
    if (n2 == 'D')
        return move_cursor_left(len);
    if (n2 == 'C')
        return move_cursor_right(line, len);
    return 0;
}
