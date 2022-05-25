/*
** EPITECH PROJECT, 2022
** history.h
** File description:
** history
*/

#ifndef HISTORY_H_
    #define HISTORY_H_

    #include <stdio.h>

static const char history[] = ".history";
static const char tab[] = "    ";

typedef struct history_s {
    int number;
    char *command;
} history_t;

typedef struct stock_s {
    history_t **history;
    int index;
    int number;
} stock_t;

char *int_to_char(int nb);
char **str_to_array(char *str, char *separator);
char *epurstr(char *src);

void write_history_parameter(FILE *fd_history, char *line, stock_t *stock);

stock_t *get_history(FILE *fd_history);
char *history_command(stock_t *stock, FILE *fd_history, char *line);
void free_close_history(FILE *fd_history, stock_t *stock);

/* history/utils.c */
char *my_memset_reverse(char *str, char c, int n);
char *my_strcat_malloc(char *dest, char const *src);
char *my_remalloc(char *final, char const *src);

#endif /* !HISTORY_H_ */
