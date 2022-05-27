/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** pipes
*/

#include "lex.h"
#include "mysh.h"
#include "my.h"
#include "parse.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

// Returns -1 for ambiguous redirect
// Returns -2 for no redirect
// Returns the index of the redirect otherwise
int find_redirect_of_type(struct lex_token *tokens, int end, char dest)
{
    int i = 0;

    while (!(tokens[i].type == TOKEN_REDIRECT && tokens[i].word[0] == dest)) {
        if (i == end)
            return FD_NONE;
        i++;
    }
    for (int j = i + 1; j < end; j++)
        if (tokens[j].type == TOKEN_REDIRECT && tokens[j].word[0] == dest)
            return FD_ERR;
    return i;
}

int redirect_stdout(struct lex_token *tokens, int end)
{
    int i = find_redirect_of_type(tokens, end, '>');
    int j = i + 1;
    int redirect;

    if (i == FD_NONE)
        return FD_NONE;
    if (i == FD_ERR)
        return my_puterr(ERR_AMB_OUT), FD_ERR;
    while (tokens[j].type == TOKEN_SPACE)
        j++;
    if (tokens[j].type != TOKEN_WORD)
        return my_puterr(ERR_NO_REDIRECT), FD_ERR;
    tokens[j].type = TOKEN_WORD_IGN;
    redirect = open(tokens[j].word,
        O_CREAT | O_WRONLY | (tokens[i].word[1] ? O_APPEND : O_TRUNC), 0664);
    if (redirect == -1)
        return my_perror(tokens[j].word), FD_ERR;
    return move_fd_with_copy(redirect, 1);
}

int heredoc_loop(int output, char *eof, char *line, size_t *allocsiz)
{
    char *strip;
    int linesiz;

    if (isatty_advanced(0, false))
        my_putstr("? ");
    linesiz = getline(&line, allocsiz, stdin);
    if (linesiz == -1)
        return 1;
    strip = my_strdup(line);
    if (linesiz > 0 && strip[linesiz - 1] == '\n')
        strip[linesiz - 1] = '\0';
    if (!my_strcmp(strip, eof)) {
        free(strip);
        return 1;
    }
    free(strip);
    write(output, line, linesiz);
    return 0;
}

int parse_heredoc(char *eof)
{
    char *line = NULL;
    size_t allocsiz = 0;
    int pipes[2];

    if (pipe(pipes))
        return FD_ERR;
    while (!heredoc_loop(pipes[1], eof, line, &allocsiz));
    free(line);
    close(pipes[1]);
    return move_fd_with_copy(pipes[0], 0);
}

int redirect_stdin(struct lex_token *tokens, int end)
{
    int i = find_redirect_of_type(tokens, end, '<');
    int j = i + 1;
    int redirect;

    if (i == FD_NONE)
        return FD_NONE;
    if (i == FD_ERR)
        return my_puterr(ERR_AMB_IN), FD_ERR;
    while (tokens[j].type == TOKEN_SPACE)
        j++;
    if (tokens[j].type != TOKEN_WORD)
        return my_puterr(ERR_NO_REDIRECT), FD_ERR;
    tokens[j].type = TOKEN_WORD_IGN;
    if (tokens[i].word[1])
        return parse_heredoc(tokens[j].word);
    redirect = open(tokens[j].word, O_RDONLY);
    if (redirect == -1)
        return my_perror(tokens[j].word), FD_ERR;
    return move_fd_with_copy(redirect, 0);
}
