/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** test path
*/

#include "mysh.h"

#include <criterion/criterion.h>

Test(path, relative)
{
    cr_assert_str_eq(get_path("./mysh"), "./mysh");
}

Test(path, relative2)
{
    cr_assert_str_eq(get_path("antman/antman"), "antman/antman");
}

Test(path, absolute)
{
    cr_assert_str_eq(get_path("/bin/ls"), "/bin/ls");
}

Test(path, in_path)
{
    char *path = get_path("ls");

    cr_assert(path != 0);
    cr_assert_str_neq(path, "ls");
}

Test(path, not_in_path)
{
    char *path = get_path("nonexistant_command_i_hope");
    
    cr_assert_null(path);
}

Test(path, no_path)
{
    my_setenv("PATH=", NULL);
    cr_assert_null(get_path("ls"));
}

Test(path, empty_path_component)
{
    my_setenv("PATH=", "/bin:");
    cr_assert_str_eq(get_path("unit_tests"), "./unit_tests");
}
