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
#include <string.h>

void commit_word(struct lex_status *status)
{
    int n = status->offset - status->curr.index;

    if (n <= 0) {
        status->curr.type = TOKEN_START;
        return;
    }
    status->curr.word = strndup(status->line + status->curr.index, n);
    dynarray_append(status->position, &status->curr);
    status->curr.index = status->offset;
    status->curr.type = TOKEN_START;
    status->curr.children = (struct lex_dynarray) {0};
}

void handle_char(struct lex_status *status)
{
    char c = status->line[status->offset];
    enum lex_validity valid = valid_in_curr_word(status);

    if (valid == LEX_INVALID)
        commit_word(status);
    if (valid != LEX_ALWAYS)
        find_token_type(status, c);
    if (status->curr.type == TOKEN_START)
        status->curr.type = TOKEN_WORD;
}

struct lex_token *lex_line(char *line)
{
    struct lex_dynarray result;
    struct lex_status status = { line, &result, &result, 0, {0}, false };

    dynarray_init(&result);
    for (status.offset = 0; status.line[status.offset] && !status.errored;
         status.offset++)
        handle_char(&status);
    commit_word(&status);
    dynarray_append(&result,
        &(struct lex_token) { NULL, 0, status.offset, {0}, NULL });
    if (status.position != status.root) {
        my_puterr("Too many ('s.\n");
        status.errored = true;
    }
    if (status.errored) {
        free_tokens(&result.array);
        return NULL;
    }
    return result.array;
}
