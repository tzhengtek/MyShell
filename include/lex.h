/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** lex header
*/

#pragma once

#include <stdbool.h>
#include <limits.h>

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
    /// Current value is a number
    TOKEN_HISTORY,
    /// Token is a double quoted-string (contains subtokens)
    TOKEN_DBL_QUOTE,
    /// Token is a single quoted-string (no subtokens)
    TOKEN_SGL_QUOTE,
    /// Token is a backtick-enclosed expression (contains subtokens)
    TOKEN_BACKTICK,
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
    /// True if an error occurred
    bool errored;
    /// True to try to recover from errors
    bool ignore_errors;
};

enum lex_validity {
    /// This char is always invalid in this token
    LEX_INVALID,
    /// LEX_ACTIONS should be consulted for action
    LEX_MAYBE,
    /// This char must be captured by this token
    LEX_ALWAYS,
    /// This char must be captured by this token, and terminates it
    LEX_TERMINATES,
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
    ['!'] = { COMMIT_SWITCH, TOKEN_HISTORY},
    ['\''] = { COMMIT_SWITCH, TOKEN_SGL_QUOTE },
    ['"'] = { COMMIT_SWITCH_ENTER, TOKEN_DBL_QUOTE },
    ['`'] = { COMMIT_SWITCH_ENTER, TOKEN_BACKTICK },
};

static struct lex_action const LEX_ACTIONS_DBL_QUOTE[UCHAR_MAX] = {
    ['$'] = { COMMIT_SWITCH, TOKEN_VAR },
    ['!'] = { COMMIT_SWITCH, TOKEN_HISTORY},
    ['"'] = { COMMIT_EXIT, TOKEN_DBL_QUOTE },
};

static struct lex_action const LEX_ACTIONS_BACKTICK[UCHAR_MAX] = {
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
    ['!'] = { COMMIT_SWITCH, TOKEN_HISTORY},
    ['\''] = { COMMIT_SWITCH, TOKEN_SGL_QUOTE },
    ['"'] = { COMMIT_SWITCH_ENTER, TOKEN_DBL_QUOTE },
    ['`'] = { COMMIT_EXIT, TOKEN_BACKTICK },
};

struct loc_var;
struct tab_var;

void dynarray_init(struct lex_dynarray *array);
void dynarray_append(
    struct lex_dynarray *array, struct lex_token const *value);

void debug_print_tokens(struct lex_token *list);
struct lex_token *lex_line(char *line, bool ignore_errors);

void commit_word(struct lex_status *status);
void commit_exit(struct lex_status *status);

enum lex_validity valid_in_curr_word(struct lex_status *status);
void find_token_type(struct lex_status *status, unsigned char c);

void free_tokens(struct lex_token **tokens);
void free_token_simple(struct lex_dynarray *tokens);

void insert_variable_contents(struct lex_dynarray *dest, char *tmp);
