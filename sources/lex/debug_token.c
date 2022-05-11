/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** debug_token
*/

#include "lex.h"
#include "my.h"

void debug_print_tokens(struct lex_token *list)
{
    for (int i = 0; list[i].word; i++) {
        my_printf("[%d] %s\n", list[i].type, list[i].word);
    }
}
