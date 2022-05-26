/*
** EPITECH PROJECT, 2022
** cleanup
** File description:
** autofree etc
*/

#pragma once

#include <stdlib.h>
#include <unistd.h>

static inline void autocleanup_free(void *val)
{
    free(*(void **) val);
}

#define AUTOFREE __attribute__((cleanup(autocleanup_free)))
