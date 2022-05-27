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
    char **array = my_str_to_word_array(cmd);

    history->number = my_getnbr(array[0]);
    history->command = my_strdup(cmd);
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

static void add_history(struct stock *stock, char *clean_line)
{
    char *history = NULL;
    history = write_history_parameter(clean_line, stock);
    stock->history =
        realloc(stock->history, sizeof(struct history[stock->index + 1]));
    stock->history[stock->index].number = stock->number;
    stock->history[stock->index].command = my_strdup(history);
    stock->index++;
    stock->number++;
    free(history);
}

char *history_command(struct stock *stock, char *line)
{
    char *clean_line = epurstr(line);

    if (my_strcmp(clean_line, "\0") != 0)
        add_history(stock, clean_line);
    if (my_strcmp(clean_line, "history") == 0) {
        free(line);
        for (int i = 1; i < stock->index; i++)
            my_printf("%s", stock->history[i].command);
        line = my_strdup("\n");
    }
    free(clean_line);
    return line;
}

void free_close_history(struct stock stock)
{
    for (int i = 1; i < stock.index; i++)
        free(stock.history[i].command);
    free(stock.history);
    fclose(fd_history);
}
