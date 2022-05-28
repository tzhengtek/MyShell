/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** process init
*/

#include "parse.h"
#include "mysh.h"
#include "lex.h"
#include "my.h"

#include <unistd.h>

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
    if (is_token_arr_empty(tokens, end) && (out->background || piped
        || out->stdin != FD_NONE || out->stdout != FD_NONE))
        return my_puterr(ERR_NULL_CMD), 1;
    return 0;
}

int init_process(struct lex_token *tokens, struct process *out, bool piped,
    int *laststatus)
{
    int end = find_inst_end(tokens);

    out->tokens = tokens;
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
