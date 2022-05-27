/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** debug_token
*/

#include "lex.h"
#include "my.h"

static void debug_print_tree(struct lex_token *list, int indent)
{
    for (int i = 0; list[i].word; i++) {
        my_printf("%*s[%d] %s\n", indent, "", list[i].type, list[i].word);
        if (list[i].children.size)
            debug_print_tree(list[i].children.array, indent + 4);
    }
}

void debug_print_tokens(struct lex_token *list)
{
    debug_print_tree(list, 0);
}
