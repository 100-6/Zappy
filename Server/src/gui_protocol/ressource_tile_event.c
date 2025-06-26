/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** team_event
*/

#include "gui_protocol.h"

void send_ressource_tile(server_t *server, player_client_t *player)
{
    tile_t *tile;
    char msg[128];

    tile = &server->config.map.tiles[player->y][player->x];
    snprintf(msg, sizeof(msg),
        "bct %d %d %d %d %d %d %d %d %d\n",
        player->x, player->y,
        tile->resources[FOOD],
        tile->resources[LINEMATE],
        tile->resources[DERAUMERE],
        tile->resources[SIBUR],
        tile->resources[MENDIANE],
        tile->resources[PHIRAS],
        tile->resources[THYSTAME]);
    send_to_all_gui(server, msg);
}
