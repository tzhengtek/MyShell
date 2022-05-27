/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** utils
*/

#include <stdlib.h>
#include "my.h"

char *my_strcat_malloc(char *dest, char const *src)
{
    int size_dest = my_strlen(dest);
    int size_src = my_strlen(src);
    char *str = malloc(sizeof(char) * (size_dest + size_src + 1));
    int i = 0;

    // my_memcpy(str, dest, size_dest);
    // my_printf("HAHAHHA %s %s\n", str, dest);
    // str = my_strcat(str, src);
    // my_memcpy(str, src, size_src);
    for (int j = 0; dest[j] != '\0'; j++) {
        str[i] = dest[j];
        i++;
    }
    for (int j = 0; src[j] != '\0'; j++) {
        str[i] = src[j];
        i++;
    }
    str[i] = '\0';
    return str;
}

char *my_remalloc(char *final, char const *src)
{
    char *save = NULL;

    save = my_strdup(final);
    free(final);
    final = my_strcat_malloc(save, src);
    free(save);
    return final;
}

char *my_memset_reverse(char *str, char c, int n)
{
    for (int i = my_strlen(str); i > n; i--)
        str[i - 1] = c;
    return str;
}
