/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** move_cursor
*/

#include <ncurses.h>
#include <termios.h>
#include <unistd.h>

#include "my.h"
#include "get_user_input.h"

static int reset_tc(struct termios *oldt)
{
    tcsetattr(STDIN_FILENO, TCSANOW, oldt);
    return 1;
}

int get_user_input(char **line)
{
    char c;
    int len = 0;
    int status;
    static struct termios oldt;
    static struct termios newt;

    set_shell_settings(&oldt, &newt);
    while (1) {
        c = getchar();
        status = special_case(c, line, &len);
        if (status == CASE_CONTINUE)
            continue;
        if (status == CASE_END)
            return reset_tc(&oldt);
        if (status == CASE_STOP)
            break;
        inset_char(line, &len, c);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return 0;
}
