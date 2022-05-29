/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** variable replacements
*/

#include "replacements.h"
#include "lex.h"
#include "cleanup.h"
#include "mysh.h"
#include "my.h"
#include "time.h"
#include <stdlib.h>
#include <stdio.h>

static int handle_builtin_variable(
    struct lex_token const *token, int *laststatus,
    struct lex_dynarray *result)
{
    char *cnt;
    struct lex_token res = *token;

    if (token->word[1] == '?') {
        cnt = malloc(sizeof(char[4]));
        snprintf(cnt, 4, "%u", *laststatus & 0xff);
        res.word = cnt;
        res.type = TOKEN_WORD;
        dynarray_append(result, &res);
        return 1;
    }
    return 0;
}

// a simplistic lexer, just for spaces and words
void insert_variable_contents(struct lex_dynarray *dest, char *tmp)
{
    struct lex_status status = { tmp, dest, dest, 0, {0}, 0 };
    bool is_space;

    status.curr.type = TOKEN_WORD;
    while (tmp[status.offset]) {
        is_space = status.curr.type == TOKEN_SPACE;
        if ((LEX_ACTIONS[(unsigned char) tmp[status.offset]].type
            == TOKEN_SPACE) != is_space) {
            commit_word(&status);
            status.curr.type = is_space ? TOKEN_WORD : TOKEN_SPACE;
        }
        status.offset++;
    }
    commit_word(&status);
}

int handle_variable_replacements(
    struct lex_token const *token, int *laststatus,
    struct tab_var *tab, struct lex_dynarray *result)
{
    AUTOFREE char *dup_arg = my_concat(2, token->word, "=");
    char *tmp;

    if (handle_builtin_variable(token, laststatus, result))
        return 0;
    if ((tmp = my_getvar(token->word + 1, *tab)) ||
        (tmp = my_getenv(dup_arg + 1))) {
        insert_variable_contents(result, tmp);
        return 0;
    } else {
        dprintf(2, "%s: Undefined variable.\n", token->word + 1);
        *laststatus = 1;
        return 1;
    }
}
