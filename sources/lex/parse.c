/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** parse lexed tokens
*/

#include "lex.h"
#include "my.h"
#include "mysh.h"
#include "parse.h"

#include <stdlib.h>
#include <unistd.h>

int find_inst_end(struct lex_token *tokens)
{
    int i = 0;

    while (!(tokens[i].word == NULL || tokens[i].type == TOKEN_SINOP))
        i++;
    return i;
}

static bool is_empty(struct lex_token *tokens, int end)
{
    for (int i = 0; i < end; i++) {
        if (tokens[i].type == TOKEN_WORD
            || tokens[i].type == TOKEN_PARENTHESES)
            return false;
    }
    return true;
}

static bool check_proc_errors(struct lex_token *tokens, struct process *out,
    bool piped)
{
    int end = find_inst_end(tokens);

    if (out->stdout == FD_ERR || out->stdin == FD_ERR)
        return 1;
    if (out->stdout != FD_NONE && out->background)
        return my_puterr(ERR_AMB_OUT), 1;
    if (out->stdin != FD_NONE && piped)
        return my_puterr(ERR_AMB_IN), 1;
    if (is_empty(tokens, end) && (out->background || piped
        || out->stdin != FD_NONE || out->stdout != FD_NONE))
        return my_puterr(ERR_NULL_CMD), 1;
    return 0;
}

int init_process(struct lex_token *tokens, struct process *out, bool piped,
    int *laststatus)
{
    int end = find_inst_end(tokens);

    out->stdin = redirect_stdin(tokens, end);
    out->stdout = redirect_stdout(tokens, end);
    out->background = tokens[end].word != NULL && tokens[end].word[0] == '|'
        && tokens[end].word[1] != '|';
    if (check_proc_errors(tokens, out, piped)) {
        *laststatus = 1;
        return 1;
    }
    if (out->background) {
        if (pipe(out->pipe)) {
            *laststatus = 1;
            return -1;
        }
        out->stdout = move_fd_with_copy(out->pipe[1], 1);
    }
    out->words = get_args_from_tokens(tokens, end);
    return 0;
}

void parse_exec_tokens(struct lex_token *tokens, int *laststatus,
    int stdin_restore, struct tab_var *tab)
{
    int end = find_inst_end(tokens);
    int next_stdin = -1;
    struct process process;

    if (handle_replacements(tokens, laststatus, *tab))
        return;
    if (init_process(tokens, &process, stdin_restore >= 0, laststatus))
        return restore_redirected(process.stdout, process.stdin);
    process.tab = tab;
    process.laststatus = laststatus;
    exec(&process, laststatus);
    free_array(process.words);
    restore_redirected(process.stdout, process.stdin);
    if (process.background)
        next_stdin = move_fd_with_copy(process.pipe[0], 0);
    skip_command(tokens, &end, laststatus);
    if (tokens[end].word != NULL)
        parse_exec_tokens(tokens + end + 1, laststatus, next_stdin, tab);
    if (process.background)
        move_fd(next_stdin, 0);
}
