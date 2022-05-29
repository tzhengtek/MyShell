/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** handle double quotes replacements
*/

#include "mysh.h"
#include "replacements.h"
#include "lex.h"
#include "parse.h"

int handle_quotes(
    struct lex_token const *token,
    int *laststatus, struct tables *tabs,
    struct lex_dynarray *dest)
{
    int start = dest->size;

    for (int i = 0; token->children.array[i].word; i++)
        if (handle_one(&token->children.array[i], laststatus, tabs, dest))
            return 1;
    for (int i = start; i < dest->size; i++) {
        if (dest->array[i].type == TOKEN_SPACE)
            dest->array[i].type = TOKEN_WORD;
    }
    return 0;
}
