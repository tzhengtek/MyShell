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
#include "cleanup.h"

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

char *find_filename(struct lex_token *tokens, int redirect)
{
    int i = redirect + 1;
    char *tmp;
    char *ret;

    while (tokens[i].type == TOKEN_SPACE)
        i++;
    if (tokens[i].type != TOKEN_WORD)
        return my_puterr(ERR_NO_REDIRECT), NULL;
    ret = my_strdup(tokens[i].word);
    tokens[i].type = TOKEN_WORD_IGN;
    i++;
    while (tokens[i].type == TOKEN_WORD) {
        tmp = ret;
        ret = my_concat(2, tmp, tokens[i].word);
        free(tmp);
        tokens[i].type = TOKEN_WORD_IGN;
        i++;
    }
    return ret;
}

int redirect_stdout(struct lex_token *tokens, int end)
{
    int i = find_redirect_of_type(tokens, end, '>');
    AUTOFREE char *name = NULL;
    int redirect;

    if (i == FD_NONE)
        return FD_NONE;
    if (i == FD_ERR)
        return my_puterr(ERR_AMB_OUT), FD_ERR;
    name = find_filename(tokens, i);
    if (!name)
        return FD_ERR;
    redirect = open(name,
        O_CREAT | O_WRONLY | (tokens[i].word[1] ? O_APPEND : O_TRUNC), 0664);
    if (redirect == -1)
        return my_perror(name), FD_ERR;
    return move_fd_with_copy(redirect, 1);
}

int redirect_stdin(struct lex_token *tokens, int end)
{
    int i = find_redirect_of_type(tokens, end, '<');
    AUTOFREE char *name = NULL;
    int redirect;

    if (i == FD_NONE)
        return FD_NONE;
    if (i == FD_ERR)
        return my_puterr(ERR_AMB_IN), FD_ERR;
    name = find_filename(tokens, i);
    if (!name)
        return FD_ERR;
    if (tokens[i].word[1])
        return parse_heredoc(name);
    redirect = open(name, O_RDONLY);
    if (redirect == -1)
        return my_perror(name), FD_ERR;
    return move_fd_with_copy(redirect, 0);
}
