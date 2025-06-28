/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** no_word
*/

#include "tool.h"

static void find_non_space_char(const char *str, int *out)
{
    if (*str != ' ')
        *out = 1;
}

int no_word(char const *str)
{
    int out = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        find_non_space_char(&str[i], &out);
        if (out == 1)
            break;
    }
    return out;
}
