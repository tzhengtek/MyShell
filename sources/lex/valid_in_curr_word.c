/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** valid_in_curr_word
*/

#include "lex.h"

static enum lex_validity valid_in_curr_token(struct lex_status *status, char c)
{
    if (status->curr.type == TOKEN_VAR)
        return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '_' ||
                c == '?' || c == '#' || c == '@') * LEX_ALWAYS;
    if (status->curr.type == TOKEN_SPACE)
        return (c == ' ' || c == '\t' || c == '\n') * LEX_ALWAYS;
    if (status->curr.type == TOKEN_ESCAPED)
        return (status->offset - status->curr.index == 1) * LEX_ALWAYS;
    if (status->curr.type == TOKEN_SGL_QUOTE)
        return c == '\'' ? LEX_TERMINATES : LEX_ALWAYS;
    return LEX_MAYBE;
}

enum lex_validity valid_in_curr_word(struct lex_status *status)
{
    char c = status->line[status->offset];

    if (status->curr.type == TOKEN_HISTORY)
        return (c >= '0' && c <= '9') * LEX_ALWAYS;
    if (status->curr.type == TOKEN_REDIRECT)
        return (status->offset - status->curr.index == 1
                && c == status->line[status->offset - 1]) * LEX_MAYBE;
    if (status->curr.type == TOKEN_SINOP &&
        !((c == '|' && status->line[status->curr.index] == '|') ||
        (c == '&' && status->line[status->curr.index] == '&')))
        return LEX_INVALID;
    return valid_in_curr_token(status, c);
}
