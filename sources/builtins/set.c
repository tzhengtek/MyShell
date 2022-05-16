/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** set
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mysh.h"
#include "my.h"

static int is_defined(const char *name, struct loc_var **var)
{
    int index = 0;

    if (var == NULL)
        return -1;
    for (; name[index] != '=' && name[index] != '\0'; index++);
    for (int i = 0; var[i] != NULL; i++) {
        if (!strncmp(var[i]->name, name, index - 1))
            return i;
    }
    return -1;
}

char *my_getvar(const char *name, struct loc_var **var)
{
    int defined_index = is_defined(name, var);

    if (defined_index == -1)
        return NULL;
    return var[defined_index]->value;
}

static void display_local_variable(struct loc_var **var)
{
    if (var == NULL)
        return;
    for (int i = 0; var[i] != NULL; i++)
        printf("%s\t%s\n", var[i]->name, var[i]->value);
}

static int define_value(char *var, struct loc_var ***local_vars,
    char *arg, int index)
{
    int defined_index = 0;
    int eq_index = 0;
    struct loc_var *tmp = NULL;

    defined_index = is_defined(arg, *local_vars);
    for (; arg[eq_index] != '=' && arg[eq_index] != '\0'; eq_index++);
    var[eq_index] = '\0';
    eq_index++;
    if (defined_index == -1) {
        tmp = malloc(sizeof(struct loc_var));
        tmp->name = strdup(arg);
        tmp->value = strdup(arg + eq_index);
        *local_vars = realloc(*local_vars, sizeof(struct loc_var *[index + 2]));
        (*local_vars)[index] = tmp;
        return 1;
    } else {
        free((*local_vars[defined_index])->value);
        (*local_vars[defined_index])->value = strdup(arg + eq_index);
        return 0;
    }
}

int set_variable(struct process *process)
{
    static int index = 0;
    char **args = process->words;

    if (!args[1]) {
        display_local_variable(*(process->local_vars));
        return 0;
    }
    for (int i = 1; args[i] != NULL; i++) {
        if (!my_char_is_upper(args[i][0]) && !my_char_is_lower(args[i][0])
            && args[i][0] != '_') {
            my_puterr("set: Variable must begin with a letter.\n");
            return 1;
        }
        if (define_value(args[i], process->local_vars, args[i], index)) {
            index++;
            (*process->local_vars)[index] = NULL;
        }
    }
    printf("address %p\n", *process->local_vars);
    display_local_variable(*process->local_vars);
    return 0;
}
