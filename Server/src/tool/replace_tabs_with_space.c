/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** replace_tabs_with_space
*/

#include "tool.h"

static void convert_tab_to_space(char *src)
{
    if (*src == '\t')
        *src = ' ';
}

void replace_tabs_with_space(char *str)
{
    char *src = str;

    if (str == NULL)
        return;
    while (*src) {
        convert_tab_to_space(src);
        src++;
    }
}
