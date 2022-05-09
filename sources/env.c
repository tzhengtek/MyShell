/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** env
*/

#include "my.h"
#include "mysh.h"

#include <stdlib.h>

char *my_getenv(char *key)
{
    for (int i = 0; environ[i]; i++) {
        if (my_starts_with(environ[i], key)) {
            return environ[i] + my_strlen(key);
        }
    }
    return NULL;
}

void my_remove_env(char **loc)
{
    int len;

    for (len = 0; loc[len]; len++);
    my_memcpy(loc, loc + 1, len * sizeof(char *));
    loc[len - 1] = NULL;
}

void my_replace_env(char **loc, char *key, char *value)
{
    if (value == NULL) {
        my_remove_env(loc);
        return;
    }
    *loc = my_concat(2, key, value);
}

void ensure_env_size(int actual_size)
{
    static int size = 0;
    char **tmp_environ;

    if (size == 0) {
        size = actual_size + 1;
        tmp_environ = malloc(sizeof(char *) * (size + 2));
        my_memcpy(tmp_environ, environ, sizeof(char *) * size);
        environ = tmp_environ;
    }
    if (actual_size == size) {
        size++;
        tmp_environ = malloc(sizeof(char *) * (size + 1));
        my_memcpy(tmp_environ, environ, sizeof(char *) * size);
        free(environ);
        environ = tmp_environ;
    }
}

void my_setenv(char *key, char *value)
{
    int actual_size;

    for (int i = 0; environ[i]; i++)
        if (my_starts_with(environ[i], key))
            return my_replace_env(environ + i, key, value);
    if (value == NULL)
        return;
    for (actual_size = 0; environ[actual_size]; actual_size++);
    ensure_env_size(actual_size);
    environ[actual_size] = my_concat(2, key, value);
    environ[actual_size + 1] = NULL;
}
