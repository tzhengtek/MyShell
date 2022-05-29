/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** history_command.c
*/

#include <stdlib.h>
#include "history.h"
#include "builtins.h"
#include "my.h"
#include "mysh.h"

static int display_history(struct stock *stock)
{
    for (int i = 1; i < stock->index; i++)
        my_printf("%s", stock->history[i].line_history);
    return 0;
}

static int delete_history(struct stock *stock)
{
    int save = stock->number;

    freopen(NULL, "w+", fd_history);
    for (int i = 0; i < stock->index; i++) {
        free(stock->history[i].command);
        free(stock->history[i].line_history);
    }
    free(stock->history);
    get_history(stock);
    stock->number = save;
    return 0;
}

int builtin_history(struct process *process)
{
    char **args = process->words;
    int history_size = process->tab->stock.index;
    int index = 0;

    if (!args[1])
        return display_history(&process->tab->stock);
    if (my_strcmp(args[1], "-c") == 0)
        return delete_history(&process->tab->stock);
    if (!my_str_isnum(args[1])) {
        my_puterr("history: Badly formed number.\n");
        return 1;
    } else {
        index = my_getnbr(args[1]);
        if (index > history_size)
            index = history_size - 1;
        for (int i = history_size - index; i < history_size; i++)
            my_printf("%s", process->tab->stock.history[i].line_history);
    }
    return 0;
}
