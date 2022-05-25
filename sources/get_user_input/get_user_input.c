/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <ncurses.h>
#include <termios.h>

#include "my.h"
#include "get_user_input.h"

// int get_cursor_pos_x()
// {
    // char buf[30] = {0};
    // int ret;
    // int i;
    // int pow;
    // char ch;
    // int x = 0;

    // write(1, "\033[6n", 4);

    // for (i = 0, ch = 0; ch != 'R'; i++ ) {
    //     ret = read(0, &ch, 1);
    //     buf[i] = ch;
    // }
    // for (i -= 2, pow = 1; buf[i] != ';'; i--, pow *= 10)
    //     x = x + ( buf[i] - '0' ) * pow;
    // return x;
// }

// void inset_char(char **line, int *len, char c)
// {
//     if (*line == NULL || my_strlen(*line) == *len) {
//         // printf("1. %d\n", my_strlen(*line));
//         // printf("end\n");
//     } else {
//         // printf("1. 0\n");
//         // printf("start\n");
//     }

//     // printf("\n");
//     // printf("111\n");
//     // printf("1. %d\n", my_strlen(*line));
//     // printf("222\n");
//     // printf("2. %d\n", *len);
//     // printf("--------------\n");
//     // if (strlen(line))
//     // {
//     //     /* code */
//     // }

//     printf("%c", c);
//     *line = realloc(*line, sizeof(char) * (*len + 2));
//     (*line)[*len] = c;
//     (*line)[*len + 1] = '\0';
//     *len = strlen(*line);
// }

int get_user_input(char **line)
{
    char c;
    int len = 0;
    int status;

    my_putstr("$> ");
    while (1) {
        c = getchar();
        status = special_case(c, *line, &len);
        if (status == 0)
            continue;
        if (status == 1)
            return 1;
        if (status == 2)
            break;
        inset_char(line, &len, c);
    }
    return 0;
}
