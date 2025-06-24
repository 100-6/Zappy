/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** movement
*/

#include "movement.h"

void move_one_step(int *x, int *y, orientation_t orientation,
    server_t *server)
{
    if (orientation == ORIENTATION_NORTH) {
        *y = (*y - 1 + server->config.height) % server->config.height;
    }
    if (orientation == ORIENTATION_EAST) {
        *x = (*x + 1) % server->config.width;
    }
    if (orientation == ORIENTATION_SOUTH) {
        *y = (*y + 1) % server->config.height;
    }
    if (orientation == ORIENTATION_WEST) {
        *x = (*x - 1 + server->config.width) % server->config.width;
    }
}

void get_coordinates_at_distance_offset(server_t *server,
    int *x, int *y, int distance)
{
    player_client_t *p = NULL;

    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i] && server->clients[i]->type == CLIENT_PLAYER) {
            p = (player_client_t *)server->clients[i];
            break;
        }
    }
    if (!p)
        return;
    for (int i = 0; i < distance; i++)
        move_one_step(x, y, p->orientation, server);
}

void move_player_in_direction(player_client_t *player,
    orientation_t direction, server_t *server)
{
    switch (direction) {
        case ORIENTATION_NORTH:
            player->y = (player->y - 1 + server->config.height)
                % server->config.height;
            break;
        case ORIENTATION_EAST:
            player->x = (player->x + 1) % server->config.width;
            break;
        case ORIENTATION_SOUTH:
            player->y = (player->y + 1) % server->config.height;
            break;
        case ORIENTATION_WEST:
            player->x = (player->x - 1 + server->config.width)
                % server->config.width;
            break;
    }
}

int get_opposite_direction(orientation_t direction)
{
    switch (direction) {
        case ORIENTATION_NORTH:
            return 5;
        case ORIENTATION_EAST:
            return 7;
        case ORIENTATION_SOUTH:
            return 1;
        case ORIENTATION_WEST:
            return 3;
        default:
            return 0;
    }
}
