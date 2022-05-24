/*
** EPITECH PROJECT, 2022
** history.h
** File description:
** history
*/

#ifndef HISTORY_H_
    #define HISTORY_H_

static const char history[] = ".history";

typedef struct history_s {
    int number;
    char **command;
    int index;
} history_t;

char *int_to_char(int nb);
char **str_to_array(char *str, char *separator);

#endif /* !HISTORY_H_ */
