/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** repeat
*/

#include <stdlib.h>
#include <string.h>
#include "mysh.h"
#include "parse.h"

int builtin_repeat(struct process *process)
{
    long count = 0;
    char *line_error;
    int return_val = 0;

    if (process->words[1] == NULL || process->words[2] == NULL) {
        dprintf(2, "repeat: Too few arguments.\n");
        return 1;
    }
    count = strtol(process->words[1], &line_error, 10);
    if (count == 0 && !strcmp(process->words[1], line_error)) {
        dprintf(2, "repeat: Badly formed number.\n");
        return 1;
    }
    process->words += 2;
    for (int i = 0; i < count; i++)
        exec(process, &return_val);
    process->words -= 2;
    return return_val;
}
