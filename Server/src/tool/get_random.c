/*
** EPITECH PROJECT, 2025
** Server
** File description:
** get_random
*/

#include "tool.h"

int get_random(int max)
{
    static bool seeded = false;

    if (!seeded) {
        srand(time(NULL));
        seeded = true;
    }
    return rand() % (max + 1);
}
