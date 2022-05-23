/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** main
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"
#include "history.h"
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

static void free_tokens(struct lex_token *tokens)
{
    for (int i = 0; tokens[i].word; i++)
        free(tokens[i].word);
    free(tokens);
}

history_t *get_history(FILE *fd_history)
{
    history_t *history = malloc(sizeof(history_t));
    char *buff = NULL;
    size_t size = 0;
    char **array = NULL;

    if (history == NULL)
        return NULL;
    while (getline(&buff, &size, fd_history) != -1) {
        history->command = my_strdup(buff);
    }
    array = str_to_array(buff, " \n\t");
    if (array == NULL)
        return NULL;
    history->number = my_getnbr(array[0]);
    return history;
}

bool mainloop(int *laststatus, struct tab_var *tab, history_t *history, FILE *fd_history)
{
    char *line = NULL;
    size_t linesize = 0;
    bool ret;
    struct lex_token *tokens;

    if (isatty(0))
        my_putstr("$> ");
    ret = getline(&line, &linesize, stdin) != -1;
    if (ret) {
        write_history_parameter(fd_history, line, history);
        history->number++;
        tokens = lex_line(line);
        if (handle_replacements(tokens, laststatus, *tab)) {
            free(line);
            free_tokens(tokens);
            return ret;
        }
        parse_exec_tokens(tokens, laststatus, -1, tab);
        free_tokens(tokens);
    }
    free(line);
    return ret;
}


void write_history_parameter(FILE *fd_history, char *line, history_t *history)
{
    char tab = '\t';
    char double_point = ':';
    time_t clock = time(NULL);
    struct tm *timeStruct = localtime(&clock);
    char *hour = int_to_char(timeStruct->tm_hour);
    char *minute = int_to_char(timeStruct->tm_min);
    char *number = int_to_char(history->number);

    if (hour == NULL || minute == NULL)
        return;
    // printf("%c%s%c%s%c%s%c%s\n", tab, number, tab, hour, double_point, minute, tab, history->command);
    fwrite(&tab, 1, sizeof(char), fd_history);
    fwrite(number, 1, sizeof(char) * my_strlen(number), fd_history);
    fwrite(&tab, 1, sizeof(char), fd_history);
    fwrite(hour, 1, sizeof(char) * my_strlen(hour), fd_history);
    fwrite(&double_point, 1, sizeof(char), fd_history);
    fwrite(minute, 1, sizeof(char) * my_strlen(minute), fd_history);
    fwrite(&tab, 1, sizeof(char), fd_history);
    fwrite(line, 1, sizeof(char) * my_strlen(line), fd_history);
    // free(hour);
    // free(minute);
    // free(number);
}

int main(void)
{
    int laststatus = 0;
    struct tab_var tab = {NULL, 0};

    FILE *fd_history = fopen(history, "a+");
    history_t *history = get_history(fd_history);
    if (history == NULL)
        return 84;
    if (fd_history == NULL)
        return 84;
    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    while (mainloop(&laststatus, &tab, history, fd_history));
    if (isatty(0))
        my_putstr("exit\n");
    fclose(fd_history);
    return laststatus;
}
