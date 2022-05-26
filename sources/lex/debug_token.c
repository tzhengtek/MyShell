/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** debug_token
*/

#include "lex.h"
#include "my.h"

static void debug_print_tree(struct lex_token *list, int indent, int count)
{
    for (int i = 0; i < count; i++) {
        my_printf("%*s[%d] %s\n", indent, "", list[i].type, list[i].word);
        debug_print_tree(list[i].children.array, indent + 4,
            list[i].children.size);
    }
}

void debug_print_tokens(struct lex_token *list)
{
    for (int i = 0; list[i].word; i++) {
        my_printf("[%d] %s\n", list[i].type, list[i].word);
        debug_print_tree(list[i].children.array, 4, list[i].children.size);
    }
}
