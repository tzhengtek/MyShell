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
#include <sys/wait.h>
#include <unistd.h>

static int subshell(struct lex_token *tokens,
    int stdin_restore, struct tables *tabs)
{
    int child_pid;
    int status;
    int laststatus = 0;
    int end = find_inst_end(tokens);
    struct lex_token *single = has_single_token(tokens, end);

    if (!single || single->type != TOKEN_PARENTHESES)
        return -1;
    child_pid = fork();
    if (!child_pid) {
        parse_exec_tokens(single->children.array,
            &laststatus, stdin_restore, tabs);
        exit(laststatus);
    }
    if (tokens[end].word != NULL && tokens[end].word[0] == '|'
        && tokens[end].word[1] != '|')
        return 0;
    waitpid(child_pid, &status, 0);
    print_status(status);
    return WIFSIGNALED(status) ? 128 + WTERMSIG(status) : WEXITSTATUS(status);
}

static void parse_next(struct process *process, struct lex_token *tokens,
    int *laststatus, struct tables *tabs)
{
    int end = find_inst_end(tokens);
    int next_stdin = -1;

    if (process->background)
        next_stdin = move_fd_with_copy(process->pipe[0], 0);
    skip_command(tokens, &end, laststatus);
    if (tokens[end].word != NULL)
        parse_exec_tokens(tokens + end + 1, laststatus, next_stdin, tabs);
    if (process->background)
        move_fd(next_stdin, 0);
}

void exec_tokens(struct process *process, int *laststatus, int stdin_restore)
{
    int subs = subshell(process->tokens, stdin_restore, process->tables);
    int end = find_inst_end(process->tokens);

    if (subs != -1) {
        *laststatus = subs;
        return;
    }
    for (int i = 0; i < end; i++) {
        if (process->tokens[i].type == TOKEN_PARENTHESES) {
            my_puterr("Badly placed ()'s.\n");
            *laststatus = 1;
            return;
        }
    }
    exec(process, laststatus);
}

void parse_exec_tokens(struct lex_token *tokens, int *laststatus,
    int stdin_restore, struct tables *tabs)
{
    struct process process;
    struct lex_dynarray replaced;

    dynarray_init(&replaced);
    if (handle_replacements(&replaced, tokens, laststatus, tabs))
        return free_token_simple(&replaced);
    if (init_process(
            replaced.array, &process, stdin_restore >= 0, laststatus)) {
        free_token_simple(&replaced);
        return restore_redirected(process.stdout, process.stdin);
    }
    process.tab = &tabs->vars;
    process.aliases = &tabs->aliases;
    process.tables = tabs;
    exec_tokens(&process, laststatus, stdin_restore);
    free_array(process.words);
    free_token_simple(&replaced);
    restore_redirected(process.stdout, process.stdin);
    parse_next(&process, tokens, laststatus, tabs);
}
