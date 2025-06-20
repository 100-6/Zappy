/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** direction
*/

#include "direction.h"

static void calculate_shortest_distance(int *dx, int *dy,
    int width, int height)
{
    if (abs(*dx) > width / 2)
        *dx = *dx > 0 ? *dx - width : *dx + width;
    if (abs(*dy) > height / 2)
        *dy = *dy > 0 ? *dy - height : *dy + height;
}

static int get_direction_from_delta(int dx, int dy)
{
    static const int direction_map[3][3] = {
        {8, 1, 2},
        {7, 0, 3},
        {6, 5, 4}
    };
    int x_index = 1;
    int y_index = 1;

    if (dx > 0)
        x_index = 2;
    else if (dx < 0)
        x_index = 0;
    if (dy > 0)
        y_index = 2;
    else if (dy < 0)
        y_index = 0;
    return direction_map[y_index][x_index];
}

int calculate_direction(player_client_t *receiver,
    player_client_t *sender, server_t *server)
{
    int dx = sender->x - receiver->x;
    int dy = sender->y - receiver->y;
    int width = server->config.width;
    int height = server->config.height;

    if (dx == 0 && dy == 0)
        return 0;
    calculate_shortest_distance(&dx, &dy, width, height);
    return get_direction_from_delta(dx, dy);
}

int adjust_direction_for_orientation(int direction,
    orientation_t orientation)
{
    int adjusted_direction = direction;

    if (direction == 0)
        return 0;
    switch (orientation) {
        case ORIENTATION_EAST:
            adjusted_direction = ((direction - 1 + 6) % 8) + 1;
            break;
        case ORIENTATION_SOUTH:
            adjusted_direction = ((direction - 1 + 4) % 8) + 1;
            break;
        case ORIENTATION_WEST:
            adjusted_direction = ((direction - 1 + 2) % 8) + 1;
            break;
        case ORIENTATION_NORTH:
        default:
            break;
    }
    return adjusted_direction;
}
