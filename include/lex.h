/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** lex header
*/

#pragma once

#include <stdbool.h>
#include <limits.h>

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
    /// Token is a parenthesis-enclosed expression (contains subtokens)
    TOKEN_PARENTHESES,
    /// Token is errored
    TOKEN_ERROR,
};

struct lex_dynarray {
    struct lex_token *array;
    int capacity;
    int size;
};

struct lex_token {
    /// a copy of the word
    char *word;
    /// the type of this token
    enum lex_token_type type;
    /// the offset from the start of the line for this token
    int index;
    /// the children of this token
    struct lex_dynarray children;
    /// the parent of this token
    struct lex_token *parent;
};

struct lex_status {
    /// The whole line we are lexing
    char *line;
    /// The root of this tree
    struct lex_dynarray *root;
    /// Where we insert new tokens
    struct lex_dynarray *position;
    /// The current offset we're at
    int offset;
    /// The current word (its `word` is not set!)
    struct lex_token curr;
    bool errored;
};

enum lex_validity {
    /// This char is always invalid in this token
    LEX_INVALID,
    /// LEX_ACTIONS should be consulted for action
    LEX_MAYBE,
    /// This char must be captured by this token
    LEX_ALWAYS,
};

struct lex_action {
    enum {
        /// Default, part of the word
        ACTION_NONE,
        /// Commit the current word, switch to new token type
        COMMIT_SWITCH,
        /// Commit if the current word isn't the same type, then switch
        COMMIT_DIFF_SWITCH,
        /// Commit the current word, switch and enter it
        /// Next tokens are children of the current token
        COMMIT_SWITCH_ENTER,
        /// Commit current and parent word, and exit it
        /// Next tokens are siblings of the parent token
        COMMIT_EXIT,
    } action;
    enum lex_token_type type;
};

static struct lex_action const LEX_ACTIONS[UCHAR_MAX] = {
    ['<'] = { COMMIT_DIFF_SWITCH, TOKEN_REDIRECT },
    ['>'] = { COMMIT_DIFF_SWITCH, TOKEN_REDIRECT },
    ['$'] = { COMMIT_SWITCH, TOKEN_VAR },
    ['\\'] = { COMMIT_SWITCH, TOKEN_ESCAPED },
    [' '] = { COMMIT_DIFF_SWITCH, TOKEN_SPACE },
    ['\t'] = { COMMIT_DIFF_SWITCH, TOKEN_SPACE },
    ['\n'] = { COMMIT_DIFF_SWITCH, TOKEN_SPACE },
    [';'] = { COMMIT_SWITCH, TOKEN_SINOP },
    ['&'] = { COMMIT_DIFF_SWITCH, TOKEN_SINOP },
    ['|'] = { COMMIT_DIFF_SWITCH, TOKEN_SINOP },
    ['('] = { COMMIT_SWITCH_ENTER, TOKEN_PARENTHESES },
    [')'] = { COMMIT_EXIT, TOKEN_PARENTHESES },
};

struct loc_var;
struct tab_var;

void dynarray_init(struct lex_dynarray *array);
void dynarray_append(struct lex_dynarray *array, struct lex_token *value);

void debug_print_tokens(struct lex_token *list);
struct lex_token *lex_line(char *line);

void commit_word(struct lex_status *status);
enum lex_validity valid_in_curr_word(struct lex_status *status);
void find_token_type(struct lex_status *status, unsigned char c);

void move_fd(int from, int to);
int move_fd_with_copy(int from, int to);

int find_redirect_of_type(struct lex_token *tokens, int end, char dest);
int redirect_stdout(struct lex_token *tokens, int end);
int redirect_stdin(struct lex_token *tokens, int end);
void restore_redirected(int stdout, int stdin);

int handle_replacements(struct lex_token *tokens, int *laststatus,
struct tab_var tab);

char **get_args_from_tokens(struct lex_token *tokens, int end);
void parse_exec_tokens(struct lex_token *tokens, int *laststatus,
    int stdin_restore, struct tab_var *tab);

void free_tokens(struct lex_token **tokens);
