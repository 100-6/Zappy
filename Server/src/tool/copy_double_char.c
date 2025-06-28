/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** copy_double_char
*/

#include "tool.h"

static void cleanup_partial_copy(char **copy, int count)
{
    for (int j = 0; j < count; j++)
        free(copy[j]);
    free(copy);
}

char **copy_double_char(char **args)
{
    char **copy = NULL;
    int count = 0;

    if (!args)
        return NULL;
    while (args[count])
        count++;
    copy = calloc(count + 1, sizeof(char *));
    if (!copy)
        return NULL;
    for (int i = 0; i < count; i++) {
        copy[i] = strdup(args[i]);
        if (!copy[i]) {
            cleanup_partial_copy(copy, i);
            return NULL;
        }
    }
    copy[count] = NULL;
    return copy;
}
