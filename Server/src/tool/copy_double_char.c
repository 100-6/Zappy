/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** copy_double_char
*/

#include "tool.h"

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
            for (int j = 0; j < i; j++)
                free(copy[j]);
            free(copy);
            return NULL;
        }
    }
    copy[count] = NULL;
    return copy;
}
