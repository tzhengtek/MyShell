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

#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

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

bool mainloop(int *laststatus, struct tab_var *tab, FILE *file)
{
    AUTOFREE char *line = NULL;
    size_t linesize = 0;
    bool ret;
    __attribute__((cleanup(free_tokens))) struct lex_token *tokens = NULL;

    if (isatty(0) && file == stdin) {
        my_putstr("$> ");
    }
    ret = getline(&line, &linesize, file) != -1;
    if (ret) {
        tokens = lex_line(line);
        if (handle_replacements(tokens, laststatus, *tab))
            return ret;
        parse_exec_tokens(tokens, laststatus, -1, tab);
    }
    return ret;
}

int main(void)
{
    int laststatus = 0;
    struct tab_var tab = {NULL, 0};

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    read_config_file(&tab, &laststatus);
    while (mainloop(&laststatus, &tab, stdin));
    if (isatty(0))
        my_putstr("exit\n");
    free_local_vars(tab);
    return laststatus;
}
