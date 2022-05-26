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
#include "cleanup.h"
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

FILE *fd_history;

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

bool mainloop(int *laststatus, struct tab_var *tab, struct stock *stock)
{
    AUTOFREE char *line = NULL;
    size_t linesize = 0;
    bool ret;
    __attribute__((cleanup(free_tokens))) struct lex_token *tokens = NULL;

    if (isatty_advanced(0, false))
        my_putstr("$> ");
    ret = getline(&line, &linesize, stdin) != -1;
    if (ret) {
        line = history_command(stock, line);
        tokens = lex_line(line);
        parse_exec_tokens(tokens, laststatus, -1, tab);
    }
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
    read_config_file(&tab, &laststatus, &stock);
    while (mainloop(&laststatus, &tab, &stock));
    if (isatty(0))
        my_putstr("exit\n");
    free_close_history(stock);
    free_local_vars(tab);
    return laststatus;
}
