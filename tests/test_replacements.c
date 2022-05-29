/*
** EPITECH PROJECT, 2022
** replacements
** File description:
** tests
*/

#include "mysh.h"
#include "lex.h"

#include <criterion/criterion.h>

#include <stdlib.h>

Test(handle_replacements, none)
{
    char *line = "./mysh -c ./echo~";
    char *expect[] = { "./mysh", "-c", "./echo~", NULL };
    struct lex_token *tok = lex_line(line, false);

    handle_replacements(tok);
    char **args = get_args_from_tokens(tok, 3);

    cr_assert_str_eq(args[0], expect[0]);
    cr_assert_str_eq(args[1], expect[1]);
    cr_assert_str_eq(args[2], expect[2]);
    cr_assert_null(args[3]);
}

Test(handle_replacements, tilde)
{
    char *line = "echo ~";
    char *expect[] = { "echo", "/root", NULL };
    struct lex_token *tok = lex_line(line, false);

    setenv("HOME", "/root", 1);

    handle_replacements(tok);
    char **args = get_args_from_tokens(tok, 3);

    cr_assert_str_eq(args[0], expect[0]);
    cr_assert_str_eq(args[1], expect[1]);
    cr_assert_null(args[2]);
}

Test(handle_replacements, tilde_complex)
{
    char *line = "ls ~/projects/minishell";
    char *expect[] = { "ls", "/home/emil/projects/minishell", NULL };
    struct lex_token *tok = lex_line(line, false);

    setenv("HOME", "/home/emil", 1);

    handle_replacements(tok);
    char **args = get_args_from_tokens(tok, 3);

    cr_assert_str_eq(args[0], expect[0]);
    cr_assert_str_eq(args[1], expect[1]);
    cr_assert_null(args[2]);
}

Test(handle_replacements, homeless)
{
    char *line = "cd ~/projects/minishell";
    char *expect[] = { "cd", "~/projects/minishell", NULL };
    struct lex_token *tok = lex_line(line, false);

    unsetenv("HOME");

    handle_replacements(tok);
    char **args = get_args_from_tokens(tok, 3);

    cr_assert_str_eq(args[0], expect[0]);
    cr_assert_str_eq(args[1], expect[1]);
    cr_assert_null(args[2]);
}
