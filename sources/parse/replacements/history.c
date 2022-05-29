/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** handle history replacement
*/

#define _GNU_SOURCE
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "my.h"
#include "mysh.h"
#include "history.h"
#include "replacements.h"
#include "lex.h"

static char *check_exist_command(struct tab_var *tab,
    struct lex_token const *token)
{
    char *tmp = NULL;
    time_t clock = time(NULL);
    struct tm *timestruct = localtime(&clock);
    char time[6];
    int index = 0;

    for (int i = 1; i < tab->stock.index; i++) {
        if (!(my_getnbr(token->word + 1) == tab->stock.history[i].number))
            continue;
        index = tab->stock.index - 1;
        tmp = my_strdup(tab->stock.history[i].command);
        my_printf("%s\n", tab->stock.history[i].command);
        free(tab->stock.history[index].line_history);
        create_time_value(timestruct->tm_hour, timestruct->tm_min, time);
        asprintf(&tab->stock.history[index].line_history,
            "%5d\t%s\t%s\n", index, time, tab->stock.history[i].command);
    }
    return tmp;
}

// this function leaks
static int replacement_history_command(int *laststatus, struct tables *tabs,
    struct lex_dynarray *result, char *tmp)
{
    struct lex_token *tokens = lex_line(tmp, false);

    if (tokens == NULL)
        return 1;
    for (int i = 0; tokens[i].word; i++)
        if (handle_one(&tokens[i], laststatus, tabs, result)) {
            free_tokens(&tokens);
            return 1;
        }
    return 0;
}

int handle_history(
    struct lex_token const *token, int *laststatus,
    struct tables *tabs, struct lex_dynarray *result)
{
    char *tmp = check_exist_command(&tabs->vars, token);

    if (tmp) {
        if (replacement_history_command(laststatus, tabs, result, tmp))
            return 1;
    } else {
        my_puterr(token->word + 1);
        my_puterr(": Event not found.\n");
    }
    free(tmp);
    return 0;
}
