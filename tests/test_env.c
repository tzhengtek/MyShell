/*
** EPITECH PROJECT, 2022
** test
** File description:
** env
*/

#include "mysh.h"

#include <criterion/criterion.h>

Test(getenv, simple)
{
    setenv("MINISHELL", "42", 1);
    cr_assert_str_eq(my_getenv("MINISHELL="), "42");
}

Test(getenv, not_found)
{
    unsetenv("MINISHELL");
    cr_assert_null(my_getenv("MINISHELL="));
}

Test(unsetenv, simple)
{
    setenv("MINISHELL", "42", 1);
    my_setenv("MINISHELL=", NULL);
    cr_assert_null(getenv("MINISHELL"));
}

Test(unsetenv, noop)
{
    unsetenv("MINISHELL");
    my_setenv("MINISHELL=", NULL);
    cr_assert_null(getenv("MINISHELL"));
}

Test(setenv, append)
{
    unsetenv("MINISHELL");
    my_setenv("MINISHELL=", "42");
    cr_assert_str_eq(getenv("MINISHELL"), "42");
}

Test(setenv, replace)
{
    setenv("MINISHELL", "garbage", 1);
    my_setenv("MINISHELL=", "42");
    cr_assert_str_eq(getenv("MINISHELL"), "42");
}

Test(setenv, append_multiple)
{
    unsetenv("MINISHELL");
    unsetenv("TCSH");
    unsetenv("BASH");
    unsetenv("MUAHAHAHA");
    
    my_setenv("MINISHELL=", "42");
    my_setenv("TCSH=", "sucks");
    my_setenv("BASH=", "good");
    my_setenv("MUAHAHAHA=", "evil laugh");

    cr_assert_str_eq(getenv("MINISHELL"), "42");
    cr_assert_str_eq(getenv("TCSH"), "sucks");
    cr_assert_str_eq(getenv("BASH"), "good");
    cr_assert_str_eq(getenv("MUAHAHAHA"), "evil laugh");
}
