/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** look_position
*/

#include "look_utils.h"

static void calculate_north_position(look_data_t *d, int *x,
    int *y, int offset)
{
    *y = (*y - d->distance + d->server->config.height)
        % d->server->config.height;
    *x = (*x + offset + d->server->config.width)
        % d->server->config.width;
}

static void calculate_south_position(look_data_t *d, int *x,
    int *y, int offset)
{
    *y = (*y + d->distance) % d->server->config.height;
    *x = (*x - offset + d->server->config.width)
        % d->server->config.width;
}

static void calculate_east_position(look_data_t *d, int *x,
    int *y, int offset)
{
    *x = (*x + d->distance) % d->server->config.width;
    *y = (*y + offset + d->server->config.height) % d->server->config.height;
}

static void calculate_west_position(look_data_t *d, int *x,
    int *y, int offset)
{
    *x = (*x - d->distance + d->server->config.width)
        % d->server->config.width;
    *y = (*y - offset + d->server->config.height) % d->server->config.height;
}

void calculate_position_by_orientation(look_data_t *d, int *x,
    int *y, int offset)
{
    switch (d->player->orientation) {
        case ORIENTATION_NORTH:
            calculate_north_position(d, x, y, offset);
            break;
        case ORIENTATION_SOUTH:
            calculate_south_position(d, x, y, offset);
            break;
        case ORIENTATION_EAST:
            calculate_east_position(d, x, y, offset);
            break;
        case ORIENTATION_WEST:
            calculate_west_position(d, x, y, offset);
            break;
    }
}
