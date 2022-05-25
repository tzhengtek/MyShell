/*
** EPITECH PROJECT, 2022
** epurstr.c
** File description:
** epurstr
*/

#include <stdlib.h>

static int check_char(char *separator, char c)
{
    for (int i = 0; separator[i] != '\0'; i++) {
        if (separator[i] == c)
            return 1;
    }
    return 0;
}

static int check_clean_str_size(char *src, int i)
{
    if (check_char(" \t\n", src[i]) == 0)
        return 1;
    else {
        if (check_char(" \t\n", src[i + 1]) == 0 && src[i + 1] != '\0')
            return 1;
    }
    return 0;
}

static int epurstr_size(char *src)
{
    int size = 0;
    int i = 0;

    for (; src[i] == ' ' || src[i] == '\t'; i++);
    for (; src[i] != '\0'; i++)
        size += check_clean_str_size(src, i);
    return size;
}

static int check_clean_str(char *src, char *clean_str, int index, int i)
{
    if (check_char(" \t\n", src[i]) == 0) {
        clean_str[index] = src[i];
        index++;
    } else {
        if (check_char(" \t\n\0", src[i + 1]) == 0 && src[i + 1] != '\0') {
            clean_str[index] = src[i];
            index++;
        }
    }
    return index;
}

char *epurstr(char *src)
{
    int size = epurstr_size(src);
    char *clean_str = malloc(sizeof(char) * (size + 1));
    int i = 0;
    int index = 0;

    if (clean_str == NULL)
        return NULL;
    clean_str[size] = '\0';
    for (; src[i] == ' ' || src[i] == '\t'; i++);
    for (; src[i] != '\0'; i++)
        index = check_clean_str(src, clean_str, index, i);
    return clean_str;
}
