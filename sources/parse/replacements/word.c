/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** handle word replacements
*/

#include "replacements.h"
#include "my.h"
#include "lex.h"
#include "mysh.h"

#include <stdlib.h>

int handle_word(struct lex_token const *token, struct lex_dynarray *dest)
{
    char *arg = token->word;
    struct lex_token result = *token;

    if (token->type == TOKEN_WORD
        && arg[0] == '~' && (result.word = my_getenv("HOME="))) {
        result.word = my_concat(2, result.word, arg + 1);
        free(arg);
    } else {
        result.word = my_strdup(result.word);
    }
    dynarray_append(dest, &result);
    return 0;
}
