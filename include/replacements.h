/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** replacements
*/

#pragma once

struct lex_token;
struct tab_var;
struct tables;
struct lex_dynarray;

int handle_variable_replacements(
    struct lex_token const *token, int *laststatus,
    struct tab_var *tab, struct lex_dynarray *result);

int handle_word(struct lex_token const *token, struct lex_dynarray *dest);
int handle_escape(struct lex_token const *token, struct lex_dynarray *dest);
int handle_quotes(
    struct lex_token const *token,
    int *laststatus, struct tables *tabs,
    struct lex_dynarray *dest);

int handle_one(
    struct lex_token const *token, int *laststatus, struct tables *tabs,
    struct lex_dynarray *result);

int handle_alias(struct lex_token token, int *laststatus,
    struct tables *tabs, struct lex_dynarray *result);
