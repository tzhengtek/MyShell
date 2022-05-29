/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** backtick
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include "my.h"
#include "mysh.h"
#include "lex.h"
#include "parse.h"
#include "replacements.h"

static char *get_output(int fd)
{
    char *buf;
    int readed = 0;
    int total_read = 0;

    buf = malloc(sizeof(char[1024]));
    while ((readed = read(fd, buf + total_read, 1024))) {
        total_read += readed;
        buf = realloc(buf, sizeof(char[total_read + 1024]));
    }
    buf = realloc(buf, sizeof(char[total_read + 1]));
    buf[total_read] = '\0';
    return buf;
}

int handle_backtick(struct lex_token const *token,
    int *laststatus, struct tables *tabs, struct lex_dynarray *dest)
{
    int pipefd[2];
    int fd_stdout;
    char *buf;

    if (pipe(pipefd))
        return 1;
    fd_stdout = move_fd_with_copy(pipefd[1], 1);
    parse_exec_tokens(token->children.array, laststatus, -1, tabs);
    move_fd(fd_stdout, 1);
    buf = get_output(pipefd[0]);
    close(pipefd[0]);
    close(pipefd[1]);
    close(fd_stdout);
    insert_variable_contents(dest, buf);
    free(buf);
    return 0;
}
