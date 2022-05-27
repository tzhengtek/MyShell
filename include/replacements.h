/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** replacements
*/

#pragma once

struct lex_token;
struct tab_var;
struct lex_dynarray;

int handle_variable_replacements(
    struct lex_token const *token, int *laststatus,
    struct tab_var *tab, struct lex_dynarray *result);
