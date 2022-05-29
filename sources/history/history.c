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
    history->line_history = my_strdup(cmd);
    history->command = my_strdup(array[3]);
    free_array(array);
}

void get_history(struct stock *stock)
{
    char *buff = NULL;
    size_t size = 0;

    stock->history = malloc(sizeof(struct history[1]));
    stock->history[0].number = 0;
    stock->history[0].command = malloc(sizeof(char));
    stock->history[0].line_history = malloc(sizeof(char));
    stock->index = 1;
    while (getline(&buff, &size, fd_history) != -1) {
        stock->history =
            realloc(stock->history, sizeof(struct history[stock->index + 1]));
        get_one_command(buff, &stock->history[stock->index]);
        stock->index++;
    }
    stock->number = stock->history[stock->index - 1].number + 1;
    stock->start = stock->index;
    free(buff);
}

static void add_history(struct stock *stock, char *clean_line)
{
    char *history = write_history_parameter(clean_line, stock);

    stock->history =
        realloc(stock->history, sizeof(struct history[stock->index + 1]));
    stock->history[stock->index].number = stock->number;
    stock->history[stock->index].line_history = my_strdup(history);
    stock->history[stock->index].command = my_strdup(clean_line);
    stock->index++;
    stock->number++;
    free(history);
}

void history_command(struct stock *stock, char *line)
{
    char *clean_line = epurstr(line);

    if (my_strcmp(clean_line, "\0") != 0)
        add_history(stock, clean_line);
    free(clean_line);
}

void write_free_close_history(struct stock stock)
{
    int size = 0;
    char *tmp = NULL;

    for (int i = stock.start; i < stock.index; i++) {
        tmp = stock.history[i].line_history;
        size = my_strlen(stock.history[i].line_history);
        fwrite(tmp, 1, sizeof(char[size]), fd_history);
    }
    for (int i = 0; i < stock.index; i++) {
        free(stock.history[i].command);
        free(stock.history[i].line_history);
    }
    free(stock.history);
    fclose(fd_history);
}
