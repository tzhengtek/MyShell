/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** get_user_input
*/

#pragma once

#include <termios.h>

#define MY_KEY_COMMAND_LEFT 1
#define MY_KEY_COMMAND_RIGHT 5
#define MY_KEY_DELETE 127
#define MY_KEY_ESC 033
#define MY_KEY_ENTER 13
#define MY_KEY_EOF -1
#define T_GO_LEFT "\033[1D"
#define T_GO_RIGHT "\033[1C"
#define PROMPT "$> "

enum get_user_input {
    CASE_CONTINUE = 0,
    CASE_END,
    CASE_STOP,
    CASE_SUCCESS
};

/// Whether to highlight the first word
enum hfw {
    H_START = 0,
    H_IN_FW = 1 << 0,
    H_PA_FW = 1 << 1,
    H_NEXT_FILE = 1 << 2,
    H_IN_FILE = 1 << 3,
};

int get_user_input(char **line);
int special_case(char c, char **line, int *len);
void insert_char(char **line, int *len, char c);
int delete_char(char *line, int *len);
void set_shell_settings(struct termios *oldt,
    struct termios *newt);
int move_cursor(const char *line, int *len);
void refresh_colors(char *line, int len);
