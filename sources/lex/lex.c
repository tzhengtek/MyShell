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

enum lex_validity valid_in_curr_word(struct lex_status *status)
{
    char c = status->line[status->offset];

    if (status->curr.type == TOKEN_REDIRECT)
        return (status->offset - status->curr.index == 1
                && c == status->line[status->offset - 1]) * LEX_MAYBE;
    if (status->curr.type == TOKEN_SINOP &&
        !((c == '|' && status->line[status->curr.index] == '|') ||
        (c == '&' && status->line[status->curr.index] == '&')))
        return LEX_INVALID;
    if (status->curr.type == TOKEN_VAR)
        return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '_' ||
                c == '?' || c == '#' || c == '@') * LEX_ALWAYS;
    if (status->curr.type == TOKEN_SPACE)
        return (c == ' ' || c == '\t' || c == '\n') * LEX_ALWAYS;
    if (status->curr.type == TOKEN_ESCAPED)
        return (status->offset - status->curr.index == 1) * LEX_ALWAYS;
    return LEX_MAYBE;
}

static void find_token_type(struct lex_status *status, unsigned char c)
{
    struct lex_action action = LEX_ACTIONS[c];

    switch (action.action) {
    case ACTION_NONE:
        break;
    case COMMIT_SWITCH:
        commit_word(status);
        status->curr.type = action.type;
        break;
    case COMMIT_DIFF_SWITCH:
        if (status->curr.type != action.type)
            commit_word(status);
        status->curr.type = action.type;
        break;
    case COMMIT_SWITCH_ENTER:
        commit_word(status);
        dynarray_append(status->position, &(struct lex_token)
            { 0, action.type, status->curr.index, {0}, status->curr.parent });
        status->curr.parent =
            &status->position->array[status->position->size - 1];
        status->position = &status->curr.parent->children;
        status->curr.index = status->offset + 1;
        break;
    case COMMIT_EXIT:
        commit_word(status);
        if (status->curr.parent == NULL) {
            status->curr.type = TOKEN_ERROR;
            status->errored = true;
            my_puterr("Too many )'s.\n");
            break;
        }
        status->curr.parent->word = strndup(
            status->line + status->curr.parent->index,
            status->offset + 1 - status->curr.parent->index);
        status->curr.parent = status->curr.parent->parent;
        status->curr.index = status->offset + 1;
        if (!status->curr.parent)
            status->position = status->root;
        else
            status->position = &status->curr.parent->children;
        break;
    }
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
