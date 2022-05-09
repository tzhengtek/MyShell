/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** test cd
*/

#include "mysh.h"
#include "builtins.h"

#include <criterion/criterion.h>
#include <criterion/redirect.h>

#include <unistd.h>

Test(cd, change_dir)
{
    char *args[] = { "cd", "/dev", NULL };

    chdir("/");
    builtin_cd(&(struct process) { .words = args });
    cr_assert_str_eq(getcwd(NULL, 0), "/dev");
    cr_assert_str_eq(getenv("PWD"), "/dev");
    cr_assert_str_eq(getenv("OLDPWD"), "/");
}

Test(cd, too_many_arguments, .init = cr_redirect_stderr)
{
    char *args[] = { "cd", "here", "there", NULL };

    builtin_cd(&(struct process) { .words = args });
    cr_assert_stderr_eq_str("cd: Too many arguments.\n");
}

Test(cd, home_homeless, .init = cr_redirect_stderr)
{
    char *args[] = { "cd", NULL };

    unsetenv("HOME");
    builtin_cd(&(struct process) { .words = args });
    cr_assert_stderr_eq_str("cd: No home directory.\n");
}

Test(cd, home_not_found, .init = cr_redirect_stderr)
{
    char *args[] = { "cd", NULL };

    setenv("HOME", "/dir/that/shouldnt/exist", 1);
    builtin_cd(&(struct process) { .words = args });
    cr_assert_stderr_eq_str("cd: Can't change to home directory.\n");
}

Test(cd, dest_not_found, .init = cr_redirect_stderr)
{
    char *args[] = { "cd", "/dir/that/shouldnt/exist", NULL };

    builtin_cd(&(struct process) { .words = args });
    cr_assert_stderr_eq_str("/dir/that/shouldnt/exist: No such file or directory.\n");
}

Test(cd, dash)
{
    char *args1[] = { "cd", "/dev", NULL };
    char *args2[] = { "cd", "/", NULL };
    char *args3[] = { "cd", "-", NULL };

    builtin_cd(&(struct process) { .words = args1 });
    builtin_cd(&(struct process) { .words = args2 });
    builtin_cd(&(struct process) { .words = args3 });
    cr_assert_str_eq(getcwd(NULL, 0), "/dev");
}
