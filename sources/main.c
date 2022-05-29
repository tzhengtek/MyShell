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
#include "get_user_input.h"
#include "parse.h"
#include <termios.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

FILE *fd_history;

static void free_local_vars(struct tab_var tab)
{
    for (int i = 0; i < tab.size; i++) {
        free(tab.vars[i].name);
        free(tab.vars[i].value);
    }
    free(tab.vars);
}

static bool check_user_prompt(char **line, size_t *linesize)
{
    bool ret;

    if (isatty_advanced(0, false)) {
        my_putstr(PROMPT);
        if (get_user_input(line))
            return false;
        ret = true;
    } else
        ret = getline(line, linesize, stdin) != -1;
    return ret;
}

bool mainloop(int *laststatus, struct tab_var *tab)
{
    AUTOFREE char *line = NULL;
    size_t linesize = 0;
    bool ret;
    __attribute__((cleanup(free_tokens))) struct lex_token *tokens = NULL;

    if ((ret = check_user_prompt(&line, &linesize)) == false)
        return false;
    if (ret) {
        if (isatty_advanced(0, false))
            history_command(&tab->stock, line);
        tokens = lex_line(line, false);
        if (!tokens)
            return ret;
        parse_exec_tokens(tokens, laststatus, -1, tab);
    }
    return ret;
}

int main(void)
{
    int laststatus = 0;
    struct tab_var tab = {NULL, 0, 0};

    fd_history = fopen(".history", "a+");
    get_history(&tab.stock);
    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    read_config_file(&tab, &laststatus);
    while (mainloop(&laststatus, &tab));
    if (isatty(0))
        my_putstr("exit\n");
    write_free_close_history(tab.stock);
    free_local_vars(tab);
    return laststatus;
}
