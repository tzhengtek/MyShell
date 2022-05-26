/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** history
*/

#include <stdlib.h>
#include "history.h"
#include "my.h"

static void get_one_command(char *cmd, struct history *history)
{
    char **array = str_to_array(cmd, " \n\t");

    history->number = my_getnbr(array[0]);
    history->command = my_strdup(array[2]);
    free_array(array);
}

void get_history(struct stock *stock)
{
    char *buff = NULL;
    size_t size = 0;

    stock->history = malloc(sizeof(struct history[1]));
    stock->history[0].number = 0;
    stock->index = 1;
    while (getline(&buff, &size, fd_history) != -1) {
        stock->history =
            realloc(stock->history, sizeof(struct history[stock->index + 1]));
        get_one_command(buff, &stock->history[stock->index]);
        stock->index++;
    }
    stock->number = stock->history[stock->index - 1].number + 1;
    free(buff);
}

char *history_command(struct stock *stock, char *line)
{
    if (my_strcmp(line, "\n") != 0) {
        write_history_parameter(line, stock);
        stock->history =
            realloc(stock->history, sizeof(struct history[stock->index + 1]));
        stock->history[stock->index].number = stock->number;
        stock->history[stock->index].command = epurstr(line);
        stock->index++;
        stock->number++;
    }
    if (my_strcmp(line, "history\n") == 0) {
        free(line);
        line = my_strdup("cat .history\n");
    }
    return line;
}

void free_close_history(struct stock stock)
{
    for (int i = 1; i < stock.index; i++)
        free(stock.history[i].command);
    free(stock.history);
    fclose(fd_history);
}
