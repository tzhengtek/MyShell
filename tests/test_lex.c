/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** tests
*/

#include "mysh.h"
#include "lex.h"

#include <criterion/criterion.h>
#include <criterion/redirect.h>

Test(lex, simple, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n");
}

Test(lex, spaces_and_tabs, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello\thow     \t  are\t you\n"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[1] how\n"
        "[1] are\n"
        "[1] you\n");
}

Test(lex, redirect_spaced, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello > world"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[2] >\n"
        "[1] world\n");
}

Test(lex, redirect_not_spaced, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello>>world"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[2] >>\n"
        "[1] world\n");
}

Test(lex, redirect_spaced_left, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello <world"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[2] <\n"
        "[1] world\n");
}

Test(lex, redirect_spaced_right, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello> world"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[2] >\n"
        "[1] world\n");
}

Test(lex, redirect_triple, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello >>>result"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[2] >>\n"
        "[2] >\n"
        "[1] result\n");
}

Test(lex, redirect_clash, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo hello >< result"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] hello\n"
        "[2] >\n"
        "[2] <\n"
        "[1] result\n");
}

Test(lex, sinop, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line("echo before; ls ;echo after"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] before\n"
        "[3] ;\n"
        "[1] ls\n"
        "[3] ;\n"
        "[1] echo\n"
        "[1] after\n");
}

Test(lex, complex_long, .init = cr_redirect_stdout)
{
    debug_print_tokens(lex_line(
        "echo before; ls | wc -c > result.txt;echo after ;cat result.txt;"));
    cr_assert_stdout_eq_str(
        "[1] echo\n"
        "[1] before\n"
        "[3] ;\n"
        "[1] ls\n"
        "[3] |\n"
        "[1] wc\n"
        "[1] -c\n"
        "[2] >\n"
        "[1] result.txt\n"
        "[3] ;\n"
        "[1] echo\n"
        "[1] after\n"
        "[3] ;\n"
        "[1] cat\n"
        "[1] result.txt\n"
        "[3] ;\n");
}
