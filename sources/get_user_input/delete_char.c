/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** delete_char
*/

#include <stdio.h>
#include <stdbool.h>

#include "my.h"

// bool delete_tab(char *line, int *len)
// {
//     int cursor_pos;

//     if (line[*len - 1] != '\t')
//         return false;
//     cursor_pos = get_cursor_pos_x();
//     printf("\n");
//     printf("cursor_pos\t: %d\n", cursor_pos);
//     printf("cursor_pos\t: %d\n", *len);
//     return true;
// }

void delete_end(char *line, int *len)
{
    // if (delete_tab(line, len))
    //     return;
    line[*len - 1] = '\0';
    *len -= 1;
    printf("\033[1D");
    printf(" ");
    printf("\033[1D");
}

void delete_middle(char *line, int *len)
{
    int line_len = my_strlen(line);
    int move_num = my_strlen(line) - *len;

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

void delete_char(char *line, int *len)
{
    if (*len == 0)
        return;
    if (*len == my_strlen(line)) {
        delete_end(line, len);
    } else {
        delete_middle(line, len);
    }
}
