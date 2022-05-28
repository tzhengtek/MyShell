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
    struct tm *timeStruct = localtime(&clock);
    char time[6];
    char *history = NULL;

    create_time_value(timeStruct->tm_hour, timeStruct->tm_min, time);
    asprintf(&history, "%5d\t%s\t%s\n", stock->number, time, clean_cmd);
    fwrite(history, 1, sizeof(char) * my_strlen(history), fd_history);
    return history;
}
