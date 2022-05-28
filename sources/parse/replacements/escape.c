/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** escape replacements (\ and ')
*/

#include "replacements.h"
#include "my.h"
#include "lex.h"

#include <stdlib.h>

int handle_escape(struct lex_token const *token, struct lex_dynarray *dest)
{
    char *tmp = my_strdup(token->word);
    struct lex_token result = *token;

    if (result.type == TOKEN_SGL_QUOTE)
        tmp[my_strlen(tmp) - 1] = '\0';
    result.type = TOKEN_WORD;
    result.word = my_strdup(tmp + 1);
    free(tmp);
    dynarray_append(dest, &result);
    return 0;
}
