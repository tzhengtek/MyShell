/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** builtin list
*/

#pragma once

#include "builtins.h"

static const struct builtin BUILTINS[] = {
    { "cd", builtin_cd },
    { "clear", builtin_clear },
    { "env", builtin_env },
    { "setenv", builtin_setenv },
    { "unsetenv", builtin_unsetenv },
    { "exit", builtin_exit },
    { "exec", builtin_exec },
    { "set", builtin_set_variable },
    { "unset", builtin_unset_variable },
    { "alias", builtin_alias },
    { "unalias", builtin_unalias },
    { "history", builtin_history },
    { "repeat", builtin_repeat },
    { ":", builtin_do_nothing },
    { "@", builtin_at_sign },
};
