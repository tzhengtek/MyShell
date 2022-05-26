/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** get_user_input
*/

#pragma once

#include <termios.h>

int get_user_input(char **line);
int special_case(char c, char *line, int *len);
void inset_char(char **line, int *len, char c);
int delete_char(char *line, int *len);
void set_shell_settings(struct termios *oldt,
    struct termios *newt);
int get_cursor_pos_x(void);
int move_cursor(char *line, int *len);
