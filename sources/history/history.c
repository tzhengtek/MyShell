/*
** EPITECH PROJECT, 2022
** history.c
** File description:
** history
*/

#include <stdlib.h>
#include "history.h"
#include "my.h"

static history_t *get_one_command(char *cmd)
{
    history_t *history = malloc(sizeof(history_t));
    char **array = NULL;

    if (history == NULL)
        return NULL;
    array = str_to_array(cmd, " \n\t");
    history->number = my_getnbr(array[0]);
    history->command = my_strdup(array[2]);
    free_array(array);
    return history;
}

static history_t *command_history(char *line, int number)
{
    history_t *cmd = malloc(sizeof(history_t));

    if (cmd == NULL)
        return NULL;
    cmd->number = number;
    cmd->command = epurstr(line);
    if (cmd->command == NULL) {
        free(cmd);
        return NULL;
    }
    return cmd;
}

stock_t *get_history(FILE *fd_history)
{
    stock_t *stock = malloc(sizeof(stock_t));
    char *buff = NULL;
    size_t size = 0;

    stock->history = malloc(sizeof(history_t *) * 2);
    stock->history[0] = command_history("\0", 0);
    stock->history[1] = NULL;
    stock->index = 1;
    while (getline(&buff, &size, fd_history) != -1) {
        stock->history =
            realloc(stock->history, sizeof(history_t *) * (stock->index  + 2));
        stock->history[stock->index] = get_one_command(buff);
        stock->index++;
        stock->history[stock->index] = NULL;
    }
    stock->number = stock->history[stock->index - 1]->number + 1;
    free(buff);
    return stock;
}

char *history_command(stock_t *stock, FILE *fd_history, char *line)
{
    if (my_strcmp(line, "\n") != 0) {
        write_history_parameter(fd_history, line, stock);
        stock->history =
            realloc(stock->history, sizeof(history_t *) * (stock->index + 2));
        stock->history[stock->index] = command_history(line, stock->number);
        stock->index++;
        stock->history[stock->index] = NULL;
        stock->number++;
    }
    if (my_strcmp(line, "history\n") == 0) {
        free(line);
        line = my_strdup("cat .history\n");
    }
    return line;
}

void free_close_history(FILE *fd_history, stock_t *stock)
{
    for (int i = 0; stock->history[i] != NULL; i++) {
        free(stock->history[i]->command);
        free(stock->history[i]);
    }
    free(stock->history);
    free(stock);
    fclose(fd_history);
}
