/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** write_history
*/

#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include "my.h"
#include "history.h"

static char *create_time_value(int hour, int min)
{
    char *time = malloc(sizeof(char[6]));

    time[0] = ITOA(hour / 10);
    time[1] = ITOA(hour % 10);
    time[2] = ':';
    time[3] = ITOA(min / 10);
    time[4] = ITOA(min % 10);
    time[5] = '\0';
    return time;
}

static char *get_command_history(char *number, char *time, char *clean_cmd)
{
    int size = 0;
    char *history = NULL;
    char tab_number[5] = "    ";

    for (int i = my_strlen(number); i > 0; i--)
        my_memset_reverse(tab_number, '\0', my_strlen(tab_number) - 1);
    history = my_strdup(tab_number);
    history = my_remalloc(history, number);
    history = my_remalloc(history, "     ");
    history = my_remalloc(history, time);
    history = my_remalloc(history, "     ");
    history = my_remalloc(history, clean_cmd);
    history = my_remalloc(history, "\n");
    return history;
}

static int get_power_number(int value)
{
    int size = 1;

    for (; value > 1; value /= 10)
        size++;
    return size;
}

void write_history_parameter(char *line, struct stock *stock)
{
    char *clean_cmd = epurstr(line);
    time_t clock = time(NULL);
    struct tm *timeStruct = localtime(&clock);
    char *time = create_time_value(timeStruct->tm_hour, timeStruct->tm_min);
    char *number = malloc(sizeof(char[get_power_number(stock->number) + 1]));
    char *history = NULL;

    sprintf(number, "%d", stock->number);
    history = get_command_history(number, time, clean_cmd);
    fwrite(history, 1, sizeof(char) * my_strlen(history), fd_history);
    free(history);
    free(time);
    free(number);
    free(clean_cmd);
}
