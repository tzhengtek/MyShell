/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** parse header
*/

#pragma once

#include <stdbool.h>

#define FD_NONE -2
#define FD_ERR -1

#define ERR_AMB_IN "Ambiguous input redirect.\n"
#define ERR_AMB_OUT "Ambiguous output redirect.\n"
#define ERR_NO_REDIRECT "Missing name for redirect.\n"
#define ERR_NULL_CMD "Invalid null command.\n"

struct lex_token;
struct tab_var;
struct process;
struct lex_dynarray;

void move_fd(int from, int to);
int move_fd_with_copy(int from, int to);

int find_redirect_of_type(struct lex_token *tokens, int end, char dest);
int redirect_stdout(struct lex_token *tokens, int end);
int redirect_stdin(struct lex_token *tokens, int end);
void restore_redirected(int stdout, int stdin);

int handle_replacements(struct lex_dynarray *result, struct lex_token *tokens,
    int *laststatus, struct tab_var *tab);

int find_inst_end(struct lex_token *tokens);
void skip_command(struct lex_token *token, int *end, int *laststatus);
bool is_token_arr_empty(struct lex_token *tokens, int end);
struct lex_token *has_single_token(struct lex_token *tokens, int end);

int init_process(struct lex_token *tokens, struct process *out, bool piped,
    int *laststatus);

char **get_args_from_tokens(struct lex_token *tokens, int end);
void parse_exec_tokens(struct lex_token *tokens, int *laststatus,
    int stdin_restore, struct tab_var *tab);
