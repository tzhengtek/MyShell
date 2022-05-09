/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** dynarray
*/

#include "lex.h"
#include "my.h"

#include "stdlib.h"

static void dynarray_extend(struct lex_dynarray *array)
{
    struct lex_token *copy = malloc(sizeof(struct lex_token)
        * array->capacity * 2);

    array->capacity *= 2;
    my_memcpy(copy, array->array, sizeof(struct lex_token) * array->size);
    free(array->array);
    array->array = copy;
}

void dynarray_append(struct lex_dynarray *array, struct lex_token value)
{
    if (array->capacity == array->size) {
        dynarray_extend(array);
    }
    array->array[array->size++] = value;
}

void dynarray_init(struct lex_dynarray *array)
{
    array->array = malloc(sizeof(struct lex_token) * 16);
    array->capacity = 16;
    array->size = 0;
}
