/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** lex header
*/

#pragma once

#include <stdbool.h>

#define FD_NONE -2
#define FD_ERR -1

#define ERR_AMB_IN "Ambiguous input redirect.\n"
#define ERR_AMB_OUT "Ambiguous output redirect.\n"
#define ERR_NO_REDIRECT "Missing name for redirect.\n"
#define ERR_NULL_CMD "Invalid null command.\n"

enum lex_token_type {
    /// Current type is unknown/empty
    TOKEN_START,
    /// A word in the array
    TOKEN_WORD,
    /// Current word is '>', '<', '>>', '<<'
    TOKEN_REDIRECT,
    /// Single character operator '|', ';'
    /// Terminates a single argv
    TOKEN_SINOP,
    /// A handled redirect word
    TOKEN_WORD_IGN,
    /// Current word is a variable
    TOKEN_VAR,
    /// Token is a word separator, aka whitespace
    TOKEN_SPACE,
    /// Token is an escaped char ( \ + one char)
    TOKEN_ESCAPED,
};

struct lex_status {
    /// The whole line we are lexing
    char *line;
    /// The result array
    struct lex_dynarray *result;
    /// The current offset we're at
    int offset;
    /// The start of the current word
    int word_start;
    /// The type of the current word
    enum lex_token_type currtype;
};

struct lex_token {
    char *word;
    enum lex_token_type type;
};

struct lex_dynarray {
    struct lex_token *array;
    int capacity;
    int size;
};

struct loc_var;
struct tab_var;
struct tab_alias;
struct tables;

void dynarray_init(struct lex_dynarray *array);
void dynarray_append(struct lex_dynarray *array, struct lex_token value);

void debug_print_tokens(struct lex_token *list);
struct lex_token *lex_line(char *line);

void move_fd(int from, int to);
int move_fd_with_copy(int from, int to);

int find_redirect_of_type(struct lex_token *tokens, int end, char dest);
int redirect_stdout(struct lex_token *tokens, int end);
int redirect_stdin(struct lex_token *tokens, int end);
void restore_redirected(int stdout, int stdin);

int handle_replacements(struct lex_token *tokens, int *laststatus,
struct tables *tabs);
int replace_alias(struct lex_token *tokens, int *laststatus,
struct tab_alias *aliases);

char **get_args_from_tokens(struct lex_token *tokens, int end);
void parse_exec_tokens(struct lex_token *tokens, int *laststatus,
    int stdin_restore, struct tables *tabs);

void free_tokens(struct lex_token **_tokens);
