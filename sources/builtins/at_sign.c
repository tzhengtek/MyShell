/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** at_sign
*/

#define _GNU_SOURCE
#include <stdlib.h>
#include <string.h>
#include "mysh.h"
#include "my.h"

bool check_num_error(char *var, int index, int *value)
{
    char *error = NULL;
    int number = strtol(var + index, &error, 10);

    if (*error != '\0') {
        if (number == 0)
            return my_puterr("@: Expression Syntax.\n"), true;
        else
            return my_puterr("@: Badly formed number.\n"), true;
    }
    if (value)
        *value = number;
    return false;
}

static int increase_decrease_variable(char *var, struct tab_var *tab,
    char op, int index)
{
    int add = op == '+' ? 1 : -1;
    char *new_var = NULL;
    int defined_index = 0;
    int value = 0;

    var[index] = '\0';
    if (var[index + 1] != op || var[index + 2])
        return my_puterr("@: Unknown operator.\n"), 1;
    defined_index = is_defined(var, *tab);
    if (defined_index == -1) {
        asprintf(&new_var, "%s=%d", var, add);
        return (int) increase_size(new_var, tab, false, "@");
    } else {
        if (check_num_error(tab->vars[defined_index].value, 0, &value))
            return 1;
        free(tab->vars[defined_index].value);
        asprintf(&new_var, "%d", value + add);
        tab->vars[defined_index].value = new_var;
    }
    return 0;
}

int find_mode(char **args, struct tab_var *tab, int *i)
{
    int index = 0;
    char *var = get_var_and_value(args, i);

    for (; var[index] != '\0' && var[index] != '+' &&
        var[index] != '-' && var[index] != '='; index++);
    if (var[index] == '\0' || ((var[index] == '+' || var[index] == '-') &&
        var[index + 1] == '\0'))
        return my_puterr("@: Assignment missing expression.\n"), 1;
    else if (var[index] == '=')
        return (int) increase_size(var, tab, false, args[0]);
    else
        return increase_decrease_variable(var, tab, var[index], index);
}

int builtin_at_sign(struct process *process)
{
    char **args = process->words;

    if (!args[1]) {
        display_local_variable(*process->tab, false);
        return 0;
    }
    for (int i = 1; args[i] != NULL; i++) {
        if (!my_char_is_upper(args[i][0]) && !my_char_is_lower(args[i][0])
            && args[i][0] != '_')
            return my_puterr("@: Variable must begin with a letter.\n"), 1;
        if (find_mode(args, process->tab, &i))
            return 1;
    }
    return 0;
}
