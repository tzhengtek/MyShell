/*
** EPITECH PROJECT, 2022
** minishell2
** File description:
** dynarray
*/

#include "lex.h"
#include "my.h"
#include "parse.h"

#include <stdlib.h>

void dynarray_append(struct lex_dynarray *array, struct lex_token const *value)
{
    if (array->capacity == 0)
        dynarray_init(array);
    if (array->capacity == array->size) {
        array->capacity *= 2;
        array->array = realloc(array->array,
            sizeof(struct lex_token[array->capacity]));
    }
    array->array[array->size++] = *value;
}

void dynarray_init(struct lex_dynarray *array)
{
    array->array = malloc(sizeof(struct lex_token[16]));
    array->capacity = 16;
    array->size = 0;
}
