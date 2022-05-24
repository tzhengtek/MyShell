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
    if ((history->command = malloc(sizeof(char *))) == NULL) {
        free(history);
        return NULL;
    }
    if ((history->command[0] = malloc(sizeof(char))) == NULL) {
        free(history);
        free(history->command);
        return NULL;
    }
    history->index = 0;
    while (getline(&buff, &size, fd_history) != -1) {
        history->command = realloc(history->command, sizeof(char *) * (history->index + 1));
        history->command[history->index] = my_strdup(buff);
        history->index++;
    }
    history->command = realloc(history->command, sizeof(char *) * (history->index + 1));
    history->command[history->index] = NULL;
    for (int i = 0; history->command[i] != NULL; i++)
        my_printf("%s", history->command[i]);
    array = str_to_array(buff, " \n\t");
    if (array[0] != NULL)
        history->number = my_getnbr(array[0]);
    free(buff);
    free_array(array);
    return history;
}

void write_history_parameter(FILE *fd_history, char *line, history_t *history)
{
    char *tab = "    ";
    char double_point = ':';
    time_t clock = time(NULL);
    struct tm *timeStruct = localtime(&clock);
    char *hour = int_to_char(timeStruct->tm_hour);
    char *minute = int_to_char(timeStruct->tm_min);
    char *number = int_to_char(history->number);

    if (hour == NULL || minute == NULL)
        return;
    // printf("%c%s%c%s%c%s%c%s\n", tab, number, tab, hour, double_point, minute, tab, history->command);
    fwrite(tab, 1, sizeof(char) * my_strlen(tab), fd_history);
    fwrite(number, 1, sizeof(char) * my_strlen(number), fd_history);
    fwrite(tab, 1, sizeof(char) * my_strlen(tab), fd_history);
    fwrite(hour, 1, sizeof(char) * my_strlen(hour), fd_history);
    fwrite(&double_point, 1, sizeof(char), fd_history);
    fwrite(minute, 1, sizeof(char) * my_strlen(minute), fd_history);
    fwrite(tab, 1, sizeof(char) * my_strlen(tab), fd_history);
    fwrite(line, 1, sizeof(char) * my_strlen(line), fd_history);
    free(hour);
    free(minute);
    free(number);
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
        history->command = realloc(history->command, sizeof(char *) * (history->index + 2));
        history->command[history->index] = my_strdup(line);
        history->index++;
        history->command[history->index] = NULL;
        write_history_parameter(fd_history, line, history);
        history->number++;
        if (my_strcmp(line, "history\n") == 0) {
            free(line);
            line = my_strdup("cat .history\n");
        }
        tokens = lex_line(line);
        if (handle_replacements(tokens, laststatus, *tab)) {
            free(line);
            free_tokens(tokens);
            return ret;
        }
        parse_exec_tokens(tokens, laststatus, -1, tab);
        free_tokens(tokens);
        for (int i = 0; history->command[i] != NULL; i++)
            my_printf("%s", history->command[i]);
    }
    free(line);
    return ret;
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
    free_array(history->command);
    free(history);
    return laststatus;
}
