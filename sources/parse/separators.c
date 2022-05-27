/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** separators
*/

#include <string.h>

#include "parse.h"
#include "lex.h"

void skip_command(struct lex_token *token, int *end, int *laststatus)
{
    if (token[*end].word != NULL &&
        ((!strcmp(token[*end].word, "||") && !(*laststatus)) ||
        (!strcmp(token[*end].word, "&&") && *laststatus))) {
        *end += find_inst_end(token + *end + 1);
    }
}
