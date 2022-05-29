/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** find type of new token
*/

#include "lex.h"
#include "my.h"

#include <stdlib.h>
#include <string.h>

static void commit_enter(struct lex_status *status, enum lex_token_type type)
{
    commit_word(status);
    dynarray_append(status->position, &(struct lex_token)
       { 0, type, status->curr.index, {0}, status->curr.parent });
    status->curr.parent =
        &status->position->array[status->position->size - 1];
    status->position = &status->curr.parent->children;
    status->curr.index = status->offset + 1;
}

void commit_exit(struct lex_status *status)
{
    commit_word(status);
    if (status->curr.parent == NULL) {
        status->curr.type = TOKEN_ERROR;
        if (!status->ignore_errors) {
            status->errored = true;
            my_puterr("Too many )'s.\n");
        }
        return;
    }
    dynarray_append(status->position,
        &(struct lex_token) { NULL, 0, status->offset, {0}, NULL });
    status->curr.parent->word = strndup(
        status->line + status->curr.parent->index,
        status->offset + 1 - status->curr.parent->index);
    status->curr.parent = status->curr.parent->parent;
    status->curr.index = status->offset + 1;
    if (!status->curr.parent)
        status->position = status->root;
    else
        status->position = &status->curr.parent->children;
}

static void find_action_type(struct lex_status *status, unsigned char c,
    struct lex_action *action)
{
    if (status->curr.parent == NULL)
        return;
    switch (status->curr.parent->type) {
    case TOKEN_DBL_QUOTE:
        *action = LEX_ACTIONS_DBL_QUOTE[c];
        break;
    case TOKEN_BACKTICK:
        *action = LEX_ACTIONS_BACKTICK[c];
        break;
    }
}

void find_token_type(struct lex_status *status, unsigned char c)
{
    struct lex_action action = LEX_ACTIONS[c];

    find_action_type(status, c, &action);
    switch (action.action) {
    case COMMIT_SWITCH:
        commit_word(status);
        status->curr.type = action.type;
        return;
    case COMMIT_DIFF_SWITCH:
        if (status->curr.type != action.type)
            commit_word(status);
        status->curr.type = action.type;
        return;
    case COMMIT_SWITCH_ENTER:
        return commit_enter(status, action.type);
    case COMMIT_EXIT:
        return commit_exit(status);
    }
}
