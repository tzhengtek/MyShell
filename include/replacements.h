/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** replacements
*/

#pragma once

struct lex_token;
struct tab_var;

/* typedef int replacement_fn(struct lex_token *tokens, int *laststatus, */
/*     struct tab_var *tab); */

int handle_replacements(struct lex_token *tokens, int *laststatus,
    struct tab_var tab);
