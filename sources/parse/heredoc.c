/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** pipes
*/

#include "mysh.h"
#include "my.h"
#include "parse.h"

#include <stdlib.h>
#include <unistd.h>

static int heredoc_loop(int output, char *eof, char **line, size_t *allocsiz)
{
    char *strip;
    int linesiz;

    if (isatty_advanced(0, false))
        my_putstr("? ");
    linesiz = getline(line, allocsiz, stdin);
    if (linesiz == -1)
        return 1;
    strip = my_strdup(*line);
    if (linesiz > 0 && strip[linesiz - 1] == '\n')
        strip[linesiz - 1] = '\0';
    if (!my_strcmp(strip, eof)) {
        free(strip);
        return 1;
    }
    free(strip);
    write(output, *line, linesiz);
    return 0;
}

int parse_heredoc(char *eof)
{
    char *line = NULL;
    size_t allocsiz = 0;
    int pipes[2];

    if (pipe(pipes))
        return FD_ERR;
    while (!heredoc_loop(pipes[1], eof, &line, &allocsiz));
    free(line);
    close(pipes[1]);
    return move_fd_with_copy(pipes[0], 0);
}
