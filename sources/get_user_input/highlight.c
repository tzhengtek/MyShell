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

void handle_first_word(enum lex_token_type type, enum hfw *hfw)
{
    switch (type) {
    default:
        if (*hfw & H_NEXT_FILE)
            *hfw = (*hfw & ~H_NEXT_FILE) | H_IN_FILE;
        if ((*hfw & (H_PA_FW | H_NEXT_FILE | H_IN_FILE)) == 0)
            *hfw |= H_IN_FW;
        break;
    case TOKEN_SPACE:
        if (*hfw & H_IN_FW)
            *hfw = (*hfw & ~H_IN_FW) | H_PA_FW;
        if (*hfw & H_IN_FILE)
            *hfw &= ~H_IN_FILE;
        break;
    case TOKEN_SINOP:
        *hfw = H_START;
        break;
    case TOKEN_REDIRECT:
        *hfw |= H_NEXT_FILE;
        break;
    }
}

int color_for_type(enum lex_token_type type, enum hfw first_word)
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
        if (first_word & H_IN_FW)
            return 34;
        if (first_word & H_IN_FILE)
            return 35;
    }
    return 0;
}

int find_color(struct lex_token *token, int index, enum hfw *first_word)
{
    enum hfw local;
    int child = 0;

    for (int i = 0; token[i].word; i++) {
        if (index < token[i].index || index >=
            token[i].index + my_strlen(token[i].word))
            continue;
        if (token[i].children.size) {
            local = token[i].type == TOKEN_DBL_QUOTE ? H_PA_FW : H_START;
            child = find_color(token[i].children.array, index, &local);
        }
        if (child)
            return child;
        handle_first_word(token[i].type, first_word);
        return color_for_type(token[i].type, *first_word);
    }
    return 0;
}

void refresh_colors(char *line, int len)
{
    struct lex_token *lexed = lex_line(line, true);
    enum hfw first_word = H_START;

    for (int i = 0; i < len; i++)
        printf(T_GO_LEFT);
    for (int i = 0; line[i]; i++)
        printf("\033[%dm%c", find_color(lexed, i, &first_word), line[i]);
    for (int i = len; line[i]; i++)
        printf(T_GO_LEFT);
    printf("\033[0m");
    free_tokens(&lexed);
}
