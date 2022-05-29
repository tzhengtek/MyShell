/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** builtins
*/

#pragma once

struct process;
typedef int (builtin_func)(struct process *process);

builtin_func builtin_cd;
builtin_func builtin_clear;
builtin_func builtin_env;
builtin_func builtin_setenv;
builtin_func builtin_unsetenv;
builtin_func builtin_exit;
builtin_func builtin_exec;
builtin_func builtin_set_variable;
builtin_func builtin_unset_variable;
builtin_func builtin_alias;
builtin_func builtin_unalias;
builtin_func builtin_history;
builtin_func builtin_repeat;
builtin_func builtin_do_nothing;
builtin_func builtin_at_sign;

struct builtin {
    char *name;
    builtin_func *func;
};
