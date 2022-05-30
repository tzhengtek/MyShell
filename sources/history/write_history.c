/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** write_history
*/

#define _GNU_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include "my.h"
#include "history.h"

void create_time_value(int hour, int min, char *time)
{
    sprintf(time, "%02d", hour);
    time[2] = ':';
    sprintf(time + 3, "%02d", min);
}

char *write_history_parameter(char *clean_cmd, struct stock *stock)
{
    time_t clock = time(NULL);
    struct tm *timestruct = localtime(&clock);
    char time[6];
    char *history = NULL;

    create_time_value(timestruct->tm_hour, timestruct->tm_min, time);
    asprintf(&history, "%5d\t%s\t%s\n", stock->number, time, clean_cmd);
    return history;
}

void write_free_close_history(struct stock stock)
{
    int size = 0;
    char *tmp = NULL;

    if (fd_history != NULL) {
        for (int i = stock.start; i < stock.index; i++) {
            tmp = stock.history[i].line_history;
            size = my_strlen(stock.history[i].line_history);
            fwrite(tmp, 1, sizeof(char[size]), fd_history);
        }
        fclose(fd_history);
    }
    for (int i = 0; i < stock.index; i++) {
        free(stock.history[i].command);
        free(stock.history[i].line_history);
    }
    free(stock.history);
}
