/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** main
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"

#include <termios.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

static void free_tokens(struct lex_token *tokens)
{
    for (int i = 0; tokens[i].word; i++)
        free(tokens[i].word);
    free(tokens);
}

bool mainloop(int *laststatus, struct tab_var *tab)
{
    char *line = NULL;
    size_t linesize = 0;
    bool ret;
    struct lex_token *tokens;

    if (isatty(0)) {
        if (get_user_input(&line)) {
            free(line);
            return false;
        }
        ret = 1;
    } else {
        ret = getline(&line, &linesize, stdin) != -1;
    }
    // printf("line\t: %s\n", line);
    if (ret) {
        tokens = lex_line(line);
        if (handle_replacements(tokens, laststatus, *tab)) {
            free(line);
            free_tokens(tokens);
            return ret;
        }
        parse_exec_tokens(tokens, laststatus, -1, tab);
        free_tokens(tokens);
    }
    free(line);
    return ret;
}

int main(void)
{
    int laststatus = 0;
    struct tab_var tab = {NULL, 0};

    static struct termios oldt, newt;
    tcgetattr( STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag |= ~(ICANON);
    newt.c_lflag |= ~(ECHO);
    tcsetattr( STDIN_FILENO, TCSANOW, &newt);

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    while (mainloop(&laststatus, &tab));
    if (isatty(0))
        my_putstr("exit\n");
    tcsetattr( STDIN_FILENO, TCSANOW, &oldt);
    return laststatus;
}
