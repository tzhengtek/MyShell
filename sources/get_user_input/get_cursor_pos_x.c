/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** get_cursor_pos_x
*/

#include <unistd.h>

int get_cursor_pos_x(void)
{
    char buf[30] = {0};
    int i;
    int pow;
    char ch;
    int x = 0;

    write(1, "\033[6n", 4);

    for (i = 0, ch = 0; ch != 'R'; i++ ) {
        read(0, &ch, 1);
        buf[i] = ch;
    }
    for (i -= 2, pow = 1; buf[i] != ';'; i--, pow *= 10)
        x = x + ( buf[i] - '0' ) * pow;
    return x;
}
