/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** insert_char
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "my.h"
#include "get_user_input.h"

void insert_end(char **line, int *len, char c)
{
    printf("%c", c);
    *line = realloc(*line, sizeof(char[*len + 2]));
    (*line)[*len] = c;
    (*line)[*len + 1] = '\0';
    *len = my_strlen(*line);
}

void insert_middle(char **line, int *len, char c)
{
    int move_num = 0;
    int line_len = my_strlen(*line);

    for (int i = *len; (*line)[i] != '\0'; i++)
        move_num++;
    *line = realloc(*line, sizeof(char[line_len + 2]));
    memmove(&(*line)[line_len - move_num + 1], &(*line)[line_len - move_num],
        sizeof(char[move_num]));
    (*line)[line_len - move_num] = c;
    (*line)[line_len + 1] = '\0';
    *len = my_strlen(*line);
    printf("%c", c);
    for (int i = 0; i < move_num; i++)
        printf("%c", (*line)[line_len - move_num + i + 1]);
    printf("\033[%dD", move_num);
    *len -= move_num;
}

void insert_char(char **line, int *len, char c)
{
    if (*line == NULL || my_strlen(*line) == *len) {
        insert_end(line, len, c);
    } else {
        insert_middle(line, len, c);
    }
    refresh_colors(*line, *len);
}
