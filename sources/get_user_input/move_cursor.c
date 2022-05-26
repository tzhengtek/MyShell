/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <stdio.h>

#include "my.h"

static void option_left(char *line, int *len)
{
    if (*len == 0)
        return;
    printf("\033[1D");
    *len -= 1;
    while (line[*len - 1] != ' ' && *len != 0) {
        printf("\033[1D");
        *len -= 1;
    }
}

static void option_right(char *line, int *len)
{
    int line_len = my_strlen(line);

    if (line_len == *len)
        return;
    printf("\033[1C");
    *len += 1;
    while (line[*len + 1] != ' ') {
        if (*len == line_len)
            return;
        printf("\033[1C");
        *len += 1;
    }
    printf("\033[1C");
    *len += 1;
    printf("\033[1C");
    *len += 1;
}

void move_cursor(char *line, int *len)
{
    char n1 = getchar();
    char n2;

    if (n1 == 'b')
        option_left(line, len);
    if (n1 == 'f')
        option_right(line, len);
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
