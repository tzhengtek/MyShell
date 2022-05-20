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

static inline void autocleanup_close(int *val)
{
    if (*val != -1)
        close(*val);
}

#define AUTOCLOSE __attribute__((cleanup(autocleanup_close)))
