/*
** EPITECH PROJECT, 2021
** int_to_char.c
** File description:
** int_to_char
*/

#include <stdlib.h>

static int get_power(int *i, int nb)
{
    int power = 0;

    for (; *i <= nb / 10; *i = *i * 10)
        power++;
    return power;
}

char *int_to_char(int nb)
{
    int i = 1;
    int power = get_power(&i, nb);
    int p = 0;
    int j = 0;
    char *str = malloc(sizeof(char) * (power + 2));;

    if (nb == 0) {
        str[0] = '0';
        str[1] = '\0';
        return str;
    }
    for (int start = 0; start != power + 1; start++) {
        p = (nb / i);
        nb = nb - (p * i);
        i /= 10;
        str[j] = p + '0';
        j++;
    }
    str[j] = '\0';
    return str;
}