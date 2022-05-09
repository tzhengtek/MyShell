/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** test errors
*/

#include "mysh.h"

#include <criterion/criterion.h>
#include <criterion/redirect.h>

#include <errno.h>

Test(perror, classic, .init = cr_redirect_stderr)
{
    errno = ENOENT;
    my_perror("hi");
    cr_assert_stderr_eq_str("hi: No such file or directory.\n");
}

Test(perror, noexec, .init = cr_redirect_stderr)
{
    errno = ENOEXEC;
    my_perror("hi");
    cr_assert_stderr_eq_str("hi: Exec format error. Wrong Architecture.\n");
}
