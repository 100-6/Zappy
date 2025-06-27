/*
** EPITECH PROJECT, 2023
** my_strdup.c
** File description:
** dylan takougnadi
*/

#include "tool.h"
#include <unistd.h>
#include <stdlib.h>

char *my_strdup(char const *src)
{
    char *copy;
    int size = strlen(src);
    int i = 0;

    if (!src)
        return NULL;
    copy = malloc(sizeof(char) * (size + 1));
    if (!copy)
        return NULL;
    while (i < size) {
        copy[i] = src[i];
        i++;
    }
    copy[i] = '\0';
    return copy;
}
