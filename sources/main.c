/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** main
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"
#include "history.h"
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

FILE *fd_history;

static void free_tokens(struct lex_token *tokens)
{
    for (int i = 0; tokens[i].word; i++)
        free(tokens[i].word);
    free(tokens);
}

bool mainloop
(int *laststatus, struct tab_var *tab, struct stock *stock)
{
    char *line = NULL;
    size_t linesize = 0;
    bool ret;
    struct lex_token *tokens;
    if (isatty(0))
        my_putstr("$> ");
    ret = getline(&line, &linesize, stdin) != -1;
    if (ret) {
        line = history_command(stock, line);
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
    struct stock stock;

    fd_history = fopen(".history", "a+");
    get_history(&stock);
    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    while (mainloop(&laststatus, &tab, &stock));
    if (isatty(0))
        my_putstr("exit\n");
    free_close_history(stock);
    return laststatus;
}
