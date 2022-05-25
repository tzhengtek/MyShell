/*
** EPITECH PROJECT, 2022
** write_history.c
** File description:
** write_histoyr
*/

#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include "my.h"
#include "history.h"

static char *create_time_value(int value)
{
    char *time = my_strdup("00");

    time[0] = (value % 10) + '0';
    value /= 10;
    time[1] = (value % 10) + '0';
    return my_revstr(time);
}

static char *get_command_history
(char *number, char *hour, char *minute, char *clean_cmd)
{
    char *history = NULL;
    char tab_number[5] = "    ";

    for (int i = my_strlen(number); i > 0; i--)
        my_memset_reverse(tab_number, '\0', my_strlen(tab_number) - 1);
    history = my_strdup(tab_number);
    history = my_remalloc(history, number);
    history = my_remalloc(history, tab);
    history = my_remalloc(history, hour);
    history = my_remalloc(history, ":");
    history = my_remalloc(history, minute);
    history = my_remalloc(history, tab);
    history = my_remalloc(history, clean_cmd);
    history = my_remalloc(history, "\n");
    return history;
}

void write_history_parameter(FILE *fd_history, char *line, stock_t *stock)
{
    char *clean_cmd = epurstr(line);
    time_t clock = time(NULL);
    struct tm *timeStruct = localtime(&clock);
    char *hour = create_time_value(timeStruct->tm_hour);
    char *minute = create_time_value(timeStruct->tm_min);
    char *number = int_to_char(stock->history[stock->index - 1]->number + 1);
    char *history = get_command_history(number, hour, minute, clean_cmd);

    fwrite(history, 1, sizeof(char) * my_strlen(history), fd_history);
    free(history);
    free(hour);
    free(minute);
    free(number);
    free(clean_cmd);
}
