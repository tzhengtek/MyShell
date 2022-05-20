/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** lex a line
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"

#include <stdlib.h>

void commit_word(struct lex_status *status)
{
    char *word;
    int n = status->offset - status->word_start;
    enum lex_token_type type = status->currtype;

    status->currtype = TOKEN_START;
    if (n <= 0)
        return;
    word = malloc(status->offset - status->word_start + 1);
    my_strncpy(word, status->line + status->word_start, n);
    word[n] = 0;
    dynarray_append(status->result, (struct lex_token) { word, type });
    status->word_start = status->offset;
}

bool valid_in_curr_word(struct lex_status *status)
{
    char c = status->line[status->offset];

    if (status->currtype == TOKEN_REDIRECT)
        return (status->offset - status->word_start == 1
                && c == status->line[status->offset - 1]);
    if (status->currtype == TOKEN_SINOP &&
        !((c == '|' && status->line[status->word_start] == '|') ||
        (c == '&' && status->line[status->word_start] == '&')))
        return false;
    if (status->currtype == TOKEN_VAR)
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '_' ||
            c == '?' || c == '#' || c == '@';
    if (status->currtype == TOKEN_SPACE)
        return (c == ' ' || c == '\t' || c == '\n');
    if (status->currtype == TOKEN_ESCAPED)
        return status->offset - status->word_start == 1;
    return true;
}

static void find_token_type(struct lex_status *status, char c)
{
    if (c == '>' || c == '<') {
        if (status->currtype != TOKEN_REDIRECT)
            commit_word(status);
        status->currtype = TOKEN_REDIRECT;
    }
    if (c == '|' || c == ';' || c == '&') {
        if (!((c == '|' && status->line[status->word_start] == '|') ||
            (c == '&' && status->line[status->word_start] == '&')))
            commit_word(status);
        status->currtype = TOKEN_SINOP;
    }
    if (c == '$' || c == '\\') {
        commit_word(status);
        status->currtype = c == '$' ? TOKEN_VAR : TOKEN_ESCAPED;
    }
    if ((c == ' ' || c == '\t' || c == '\n')
        && status->currtype != TOKEN_SPACE) {
        commit_word(status);
        status->currtype = TOKEN_SPACE;
    }
}

void handle_char(struct lex_status *status)
{
    char c = status->line[status->offset];

    if (!valid_in_curr_word(status))
        commit_word(status);
    if (status->currtype != TOKEN_ESCAPED)
        find_token_type(status, c);
    if (status->currtype == TOKEN_START)
        status->currtype = TOKEN_WORD;
}

struct lex_token *lex_line(char *line)
{
    struct lex_dynarray result;
    struct lex_status status;

    dynarray_init(&result);
    status.line = line;
    status.result = &result;
    status.offset = 0;
    status.word_start = 0;
    status.currtype = TOKEN_START;
    for (status.offset = 0; status.line[status.offset]; status.offset++) {
        handle_char(&status);
    }
    commit_word(&status);
    dynarray_append(&result, (struct lex_token) { NULL, 0 });
    return result.array;
}
