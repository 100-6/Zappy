/*
** EPITECH PROJECT, 2025
** Server
** File description:
** resource
*/

#include "resource.h"

int get_resource_id(const char *resource_name)
{
    if (strcmp(resource_name, "food") == 0)
        return FOOD;
    if (strcmp(resource_name, "linemate") == 0)
        return LINEMATE;
    if (strcmp(resource_name, "deraumere") == 0)
        return DERAUMERE;
    if (strcmp(resource_name, "sibur") == 0)
        return SIBUR;
    if (strcmp(resource_name, "mendiane") == 0)
        return MENDIANE;
    if (strcmp(resource_name, "phiras") == 0)
        return PHIRAS;
    if (strcmp(resource_name, "thystame") == 0)
        return THYSTAME;
    return -1;
}

bool take_resource_from_tile(server_t *server, player_client_t *player,
    int resource_id)
{
    tile_t *tile = &server->config.map.tiles[player->y][player->x];

    if (tile->resources[resource_id] > 0) {
        tile->resources[resource_id]--;
        player->inventory[resource_id]++;
        send_ressource_tile(server, player);
        return true;
    }
    return false;
}

bool set_resource_on_tile(server_t *server, player_client_t *player,
    int resource_id)
{
    tile_t *tile = &server->config.map.tiles[player->y][player->x];

    if (player->inventory[resource_id] > 0) {
        player->inventory[resource_id]--;
        tile->resources[resource_id]++;
        send_ressource_tile(server, player);
        return true;
    }
    return false;
}
