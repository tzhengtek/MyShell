/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** len array
*/

#include <unistd.h>

int len_array(char **array)
{
    int len = 0;

    while (array[len] != NULL)
        len++;
    return len;
}
