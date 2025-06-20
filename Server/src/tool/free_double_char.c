/*
** EPITECH PROJECT, 2025
** Server
** File description:
** free_double_char
*/

#include "tool.h"

void free_double_char(char **str)
{
    if (str == NULL)
        return;
    for (int i = 0; str[i] != NULL; i++)
        free(str[i]);
    free(str);
}
