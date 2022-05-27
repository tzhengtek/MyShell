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

static void create_time_value(int hour, int min, char *time)
{
    sprintf(time, "%02d", hour);
    time[2] = ':';
    sprintf(time + 3, "%02d", min);
}

static int get_power_number(int value)
{
    int size = 1;

    for (; value > 0; value /= 10)
        size++;
    return size;
}

static char *get_command_history(int number, char *time, char *clean_cmd)
{
    char *history = NULL;
    char *tab = my_strdup("\0");

    for (int i = get_power_number(number); i < 5; i++) {
        tab = realloc(tab, sizeof(char[i]));
        tab = my_strcat(tab, " ");
    }
    asprintf(&history, "%s%d    %s    %s\n", tab, number, time, clean_cmd);
    free(tab);
    return history;
}

void write_history_parameter(char *line, struct stock *stock)
{
    char *clean_cmd = epurstr(line);
    time_t clock = time(NULL);
    struct tm *timeStruct = localtime(&clock);
    char time[6];
    char *history = NULL;

    create_time_value(timeStruct->tm_hour, timeStruct->tm_min, time);
    history = get_command_history(stock->number, time, clean_cmd);
    fwrite(history, 1, sizeof(char) * my_strlen(history), fd_history);
    free(history);
    free(clean_cmd);
}
