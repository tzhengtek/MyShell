/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** special_case
*/

#include <stdio.h>
#include <stdlib.h>

#include "my.h"
#include "get_user_input.h"

static int command_left(int *len)
{
    int cursor_pos = *len + my_strlen(PROMPT) + 1;

    while (my_strlen(PROMPT) + 1 < cursor_pos) {
        printf(T_GO_LEFT);
        cursor_pos--;
    }
    (*len) = 0;
    return CASE_CONTINUE;
}

static int command_right(const char *line, int *len)
{
    int cursor_pos = *len + my_strlen(PROMPT) + 1;

    while (cursor_pos < (my_strlen(PROMPT) + 1 + my_strlen(line))) {
        printf(T_GO_RIGHT);
        cursor_pos++;
    }
    *len = my_strlen(line);
    return CASE_CONTINUE;
}

static int special_case_enter(char **line)
{
    printf("\n");
    if (*line == NULL) {
        *line = malloc(sizeof(char[1]));
        (*line)[0] = '\0';
    }
    return CASE_STOP;
}

int special_case(char c, char **line, int *len)
{
    if (c == '\t')
        return CASE_CONTINUE;
    if (c == MY_KEY_COMMAND_LEFT)
        return command_left(len);
    if (c == MY_KEY_COMMAND_RIGHT)
        return command_right(*line, len);
    if (c == MY_KEY_DELETE)
        return delete_char(*line, len);
    if (c == MY_KEY_ESC)
        return move_cursor(*line, len);
    if (c == MY_KEY_EOF)
        return CASE_END;
    if (c == MY_KEY_ENTER)
        return special_case_enter(line);
    return CASE_SUCCESS;
}
