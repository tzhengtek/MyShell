/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** search in path env
*/

#include "my.h"
#include "mysh.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

static bool is_colon(char c)
{
    return c == ':';
}

char *search_path(char *pathname)
{
    char **paths = my_split(my_getenv("PATH="), &is_colon, false);
    char *concat;

    if (!paths)
        return NULL;
    for (int i = 0; paths[i]; i++) {
        concat = paths[i];
        if (concat[0] == 0)
            concat = ".";
        concat = my_concat(3, concat, "/", pathname);
        if (access(concat, X_OK) == 0) {
            free_array(paths);
            return concat;
        }
        free(concat);
    }
    free_array(paths);
    return NULL;
}

char *get_path(char *pathname)
{
    if (my_strstr(pathname, "/"))
        return my_strdup(pathname);
    return search_path(pathname);
}
