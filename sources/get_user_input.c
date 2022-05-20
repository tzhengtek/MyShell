/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <ncurses.h>
#include <termios.h>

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
}

char *get_user_input(char **line)
{
    char c;
    int len = 0;

    my_putstr("$> ");
    while (1) {
        c = getchar();
        if (c == 033) {
            move_cursor(*line, &len);
            continue;
        }
        if (c == EOF)
            return 1;
        if (c == 13) {
            printf("\n");
            break;
        }
        printf("%c", c);
        *line = realloc(*line, sizeof(char) * (len + 2));
        (*line)[len] = c;
        (*line)[len + 1] = '\0';
        len = strlen(*line);
    }
    return 0;
}
