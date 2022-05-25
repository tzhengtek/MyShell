/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** main
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"
#include "cleanup.h"

#include <termios.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int get_user_input(char **line);

static void free_tokens(struct lex_token **_tokens)
{
    struct lex_token *tokens = *_tokens;

    if (tokens == NULL)
        return;
    for (int i = 0; tokens[i].word; i++)
        free(tokens[i].word);
    free(tokens);
}

static void free_local_vars(struct tab_var tab)
{
    for (int i = 0; i < tab.size; i++) {
        free(tab.vars[i].name);
        free(tab.vars[i].value);
    }
    free(tab.vars);
}

bool mainloop(int *laststatus, struct tab_var *tab)
{
    AUTOFREE char *line = NULL;
    size_t linesize = 0;
    bool ret;
    __attribute__((cleanup(free_tokens))) struct lex_token *tokens = NULL;

    if (isatty(0)) {
        if (get_user_input(&line)) {
            free(line);
            return false;
        }
        ret = 1; // have to change
    } else {
        ret = getline(&line, &linesize, stdin) != -1;
    }
    if (ret) {
        tokens = lex_line(line);
        parse_exec_tokens(tokens, laststatus, -1, tab);
    }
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
    free_local_vars(tab);
    tcsetattr( STDIN_FILENO, TCSANOW, &oldt);
    return laststatus;
}
