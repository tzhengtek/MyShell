/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** repeat
*/

#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "mysh.h"
#include "lex.h"
#include "parse.h"

static char *concat_word_array(char **words)
{
    char *line;
    int total_length = 0;

    for (int i = 0; words[i] != NULL; i++)
        total_length += strlen(words[i]) + 1;
    line = malloc(sizeof(char[total_length + 1]));
    line[0] = '\0';
    for (int i = 0; words[i]; i++) {
        strcat(line, words[i]);
        strcat(line, " ");
    }
    return line;

}

int builtin_repeat(struct process *process)
{
    long count = 0;
    struct lex_token *tokens;
    char *line;
    char *line_error;

    if (process->words[1] == NULL || process->words[2] == NULL) {
        dprintf(2, "repeat: Too few arguments.\n");
        return 1;
    }
    count = strtol(process->words[1], &line_error, 10);
    if (count == 0 && !strcmp(process->words[1], line_error)) {
        dprintf(2, "repeat: Badly formed number.\n");
        return 1;
    }
    *process->laststatus = 0;
    process->words += 2;
    for (int i = 0; i < count; i++)
        exec(process, process->laststatus);
    process->words -= 2;
    return *process->laststatus;
}
