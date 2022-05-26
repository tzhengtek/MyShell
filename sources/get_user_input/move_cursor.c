/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <stdio.h>

#include "my.h"
#include "get_user_input.h"

static int option_left(const char *line, int *len)
{
    if (*len == 0)
        return CASE_CONTINUE;
    printf(T_GO_LEFT);
    *len -= 1;
    while (*len != 0 && line[*len - 1] != ' ') {
        printf(T_GO_LEFT);
        *len -= 1;
    }
    return CASE_CONTINUE;
}

static int option_right(const char *line, int *len)
{
    int line_len = my_strlen(line);

    if (line_len == *len)
        return CASE_CONTINUE;
    printf(T_GO_RIGHT);
    *len += 1;
    while (*len != line_len && line[*len + 1] != ' ') {
        printf(T_GO_RIGHT);
        *len += 1;
    }
    if (*len == line_len)
        return CASE_CONTINUE;
    printf(T_GO_RIGHT);
    printf(T_GO_RIGHT);
    *len += 2;
    return CASE_CONTINUE;
}

static int move_cursor_left(int *len)
{
    if (*len == 0)
        return CASE_CONTINUE;
    (*len) -= 1;
    printf(T_GO_LEFT);
    return CASE_CONTINUE;
}

static int move_cursor_right(const char *line, int *len)
{
    if (line == NULL || *len == my_strlen(line))
        return CASE_CONTINUE;
    (*len) += 1;
    printf(T_GO_RIGHT);
    return CASE_CONTINUE;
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
        return CASE_CONTINUE;
    n2 = getchar();
    if (n2 == 'D')
        return move_cursor_left(len);
    if (n2 == 'C')
        return move_cursor_right(line, len);
    return CASE_CONTINUE;
}
