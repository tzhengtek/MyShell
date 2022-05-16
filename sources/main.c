/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** main
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"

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

static struct loc_var **init_vars(void)
{
    struct loc_var **local_var = malloc(sizeof(struct loc_var *));

    local_var[0] = NULL;
    return local_var;
}

bool mainloop(int *laststatus)
{
    char *line = NULL;
    size_t linesize = 0;
    bool ret;
    struct lex_token *tokens;
    struct loc_var **local_var = init_vars();

    if (isatty(0))
        my_putstr("$> ");
    ret = getline(&line, &linesize, stdin) != -1;
    if (ret) {
        tokens = lex_line(line);
        if (handle_replacements(tokens, laststatus, local_var)) {
            free(line);
            free_tokens(tokens);
            return ret;
        }
        parse_exec_tokens(tokens, laststatus, -1, &local_var);
        free_tokens(tokens);
    }
    free(line);
    return ret;
}

int main(void)
{
    int laststatus = 0;

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    while (mainloop(&laststatus));
    if (isatty(0))
        my_putstr("exit\n");
    return laststatus;
}
