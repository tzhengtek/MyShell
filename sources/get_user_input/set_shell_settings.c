/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** set_shell_settings
*/

#include <unistd.h>
#include <termios.h>

#include "my.h"

void set_shell_settings(struct termios *oldt,
    struct termios *newt)
{
    tcgetattr(STDIN_FILENO, oldt);
    *newt = *oldt;
    newt->c_lflag |= ~(ICANON);
    newt->c_lflag |= ~(ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, newt);
    my_putstr("$> ");
}
