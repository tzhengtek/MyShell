/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** env builtin tests
*/

#include "my.h"
#include "mysh.h"
#include "builtins.h"

#include <criterion/criterion.h>
#include <criterion/redirect.h>

Test(builtin_env, env_setenv_eq, .init = cr_redirect_stdout)
{
    char *args[] = { "env", NULL };

    cr_assert_eq(builtin_env(&(struct process) { .words = args }), 0);
    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 0);
}

Test(builtin_setenv, empty)
{
    char *args[] = { "setenv", "SOMEVAR", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 0);
    cr_assert_str_eq(my_getenv("SOMEVAR="), "");
}

Test(builtin_setenv, value)
{
    char *args[] = { "setenv", "SOMEVAR", "SOMEVALUE", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 0);
    cr_assert_str_eq(my_getenv("SOMEVAR="), "SOMEVALUE");
}

Test(builtin_setenv, lowercase)
{
    char *args[] = { "setenv", "low3r_case", "SOMEVALUE", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 0);
    cr_assert_str_eq(my_getenv("low3r_case="), "SOMEVALUE");
}

Test(builtin_setenv, invalid_varstart, .init = cr_redirect_stderr)
{
    char *args[] = { "setenv", "42SH", "SOMEVALUE", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 1);
    cr_assert_stderr_eq_str("setenv: Variable must begin with a letter.\n");
}

Test(builtin_setenv, invalid_varcnt, .init = cr_redirect_stderr)
{
    char *args[] = { "setenv", "HELLO%WORLD", "SOMEVALUE", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 1);
    cr_assert_stderr_eq_str("setenv: Variable name must contain alphanumeric characters.\n");
}

Test(builtin_setenv, invalid_varcnt2, .init = cr_redirect_stderr)
{
    char *args[] = { "setenv", "HELLO;WORLD", "SOMEVALUE", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 1);
    cr_assert_stderr_eq_str("setenv: Variable name must contain alphanumeric characters.\n");
}

Test(builtin_unsetenv, simple)
{
    char *args[] = { "unsetenv", "SOMEVAR", NULL };

    my_setenv("SOMEVAR=", "me");
    cr_assert_eq(builtin_unsetenv(&(struct process) { .words = args }), 0);
    cr_assert_null(my_getenv("SOMEVAR="));
}

Test(builtin_unsetenv, fewer_args, .init = cr_redirect_stderr)
{
    char *args[] = { "unsetenv", NULL };

    cr_assert_eq(builtin_unsetenv(&(struct process) { .words = args }), 1);
    cr_assert_stderr_eq_str("unsetenv: Too few arguments.\n");
}

Test(builtin_setenv, many_args, .init = cr_redirect_stderr)
{
    char *args[] = { "setenv", "VAR", "VALUE", "WHATAMI", NULL };

    cr_assert_eq(builtin_setenv(&(struct process) { .words = args }), 1);
    cr_assert_stderr_eq_str("setenv: Too many arguments.\n");
}
