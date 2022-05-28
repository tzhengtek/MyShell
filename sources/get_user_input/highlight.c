/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** syntax highlight
*/

#include "get_user_input.h"
#include "lex.h"
#include "my.h"
#include <stdio.h>

#define HFW_START 0
#define HFW_IN 1
#define HFW_PAST 2

void handle_first_word(enum lex_token_type type, int *first_word)
{
    switch (type) {
    case TOKEN_WORD:
        if (*first_word == HFW_START)
            *first_word = HFW_IN;
        break;
    case TOKEN_SPACE:
        if (*first_word == HFW_IN)
            *first_word = HFW_PAST;
        break;
    case TOKEN_SINOP:
        *first_word = HFW_START;
    }
}

int color_for_type(enum lex_token_type type, int first_word)
{
    switch (type) {
    case TOKEN_REDIRECT:
    case TOKEN_SINOP:
        return 35;
    case TOKEN_VAR:
        return 33;
    case TOKEN_ESCAPED:
    case TOKEN_DBL_QUOTE:
    case TOKEN_SGL_QUOTE:
        return 36;
    case TOKEN_WORD:
        if (first_word == HFW_IN)
            return 34;
    }
    return 0;
}

int find_color(struct lex_token *token, int index, int *first_word)
{
    int child;

    for (int i = 0; token[i].word; i++) {
        if (index < token[i].index || index >=
            token[i].index + my_strlen(token[i].word))
            continue;
        if (token[i].children.size) {
            child = token[i].type == TOKEN_DBL_QUOTE ? HFW_PAST : HFW_START;
            child = find_color(token[i].children.array, index, &child);
            if (child)
                return child;
        }
        handle_first_word(token[i].type, first_word);
        return color_for_type(token[i].type, *first_word);
    }
    return 0;
}

void refresh_colors(char *line, int len)
{
    struct lex_token *lexed = lex_line(line, true);
    int first_word = HFW_START;

    for (int i = 0; i < len; i++)
        printf(T_GO_LEFT);
    for (int i = 0; line[i]; i++)
        printf("\033[%dm%c", find_color(lexed, i, &first_word), line[i]);
    for (int i = len; line[i]; i++)
        printf(T_GO_LEFT);
    printf("\033[0m");
    free_tokens(&lexed);
}
