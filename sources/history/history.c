/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** history
*/

#define _GNU_SOURCE
#include "lex.h"
#include "history.h"
#include "my.h"
#include "mysh.h"
#include "replacements.h"

#include <stdio.h>
#include <stdlib.h>

static bool get_one_command(char *cmd, struct history *history)
{
    struct lex_dynarray dest = {0};
    int shift = 0;

    insert_variable_contents(&dest, cmd);
    if (dest.size && dest.array[0].type == TOKEN_SPACE)
        shift++;
    if (dest.size - shift < 5)
        return false;
    history->number = my_getnbr(dest.array[shift].word);
    history->line_history = my_strdup(cmd);
    history->command = my_strdup(cmd + dest.array[shift + 4].index);
    free_token_simple(&dest);
    return true;
}

static char *get_history_path(void)
{
    char *user = my_getenv("HOME=");
    char history[] = ".42sh_history";
    char *history_path = NULL;

    if (user == NULL)
        asprintf(&history_path, "%s", history);
    else
        asprintf(&history_path, "%s/%s", user, history);
    return history_path;
}

void get_history(struct stock *stock)
{
    char *buff = NULL;
    size_t size = 0;
    char *history_path = get_history_path();

    fd_history = fopen(history_path, "a+");
    stock->history = malloc(sizeof(struct history[1]));
    stock->history[0].number = 0;
    stock->history[0].command = malloc(sizeof(char));
    stock->history[0].line_history = malloc(sizeof(char));
    stock->index = 1;
    while (getline(&buff, &size, fd_history) != -1) {
        stock->history =
            realloc(stock->history, sizeof(struct history[stock->index + 1]));
        stock->index += get_one_command(buff, &stock->history[stock->index]);
    }
    stock->number = stock->history[stock->index - 1].number + 1;
    stock->start = stock->index;
    free(history_path);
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
    for (int i = 0; line[i]; i++) {
        if (line[i] == ' ' || line[i] == '\n' || line[i] == '\t')
            continue;
        return add_history(stock, line);
    }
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
