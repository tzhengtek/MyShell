/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** delete_char
*/

#include <stdio.h>
#include <stdbool.h>

#include "my.h"
#include "get_user_input.h"

void delete_end(char *line, int *len)
{
    line[*len - 1] = '\0';
    *len -= 1;
    printf("\033[1D");
    printf(" ");
    printf("\033[1D");
}

void delete_middle(char *line, int *len)
{
    int line_len = my_strlen(line);
    int move_num = line_len - *len;

    for (int i = 0; i < move_num; i++)
        line[line_len - move_num - 1 + i] = line[line_len - move_num + i];
    line[line_len - 1] = '\0';
    *len -= 1;
    printf("\033[1D");
    for (int i = 0; i < move_num; i++)
        printf("%c", line[line_len - move_num + i - 1]);
    printf(" ");
    printf("\033[%dD", move_num + 1);
}

int delete_char(char *line, int *len)
{
    if (*len == 0)
        return CASE_CONTINUE;
    if (*len == my_strlen(line)) {
        delete_end(line, len);
    } else {
        delete_middle(line, len);
    }
    return CASE_CONTINUE;
}
