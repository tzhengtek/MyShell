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

static void free_aliases(struct tab_alias aliases)
{
    if (aliases.aliases == NULL)
        return;

    for (int i = 0; aliases.aliases[i].name != NULL; i++) {
        free(aliases.aliases[i].name);
        free(aliases.aliases[i].alias);
    }
    free(aliases.aliases);
}

bool mainloop(int *laststatus, struct tables *tabs)
{
    AUTOFREE char *line = NULL;
    size_t linesize = 0;
    bool ret;
    __attribute__((cleanup(free_tokens))) struct lex_token *tokens = NULL;

    if (isatty(0))
        my_putstr("$> ");
    ret = getline(&line, &linesize, stdin) != -1;
    if (ret) {
        tokens = lex_line(line);
        parse_exec_tokens(tokens, laststatus, -1, tabs);
    }
    return ret;
}

int main(void)
{
    int laststatus = 0;
    struct tables tabs = {{NULL, 0}, {NULL, 0}};

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    while (mainloop(&laststatus, &tabs));
    if (isatty(0))
        my_putstr("exit\n");
    free_local_vars(tabs.vars);
    free_aliases(tabs.aliases);
    return laststatus;
}
