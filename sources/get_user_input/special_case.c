/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** special_case
*/

#include <ncurses.h>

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
        if (*len == strlen(line))
            return;
        (*len) += 1;
        printf("\033[1C");
    }
    if (n2 == 'K')
        line[1] = '\0';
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
}
