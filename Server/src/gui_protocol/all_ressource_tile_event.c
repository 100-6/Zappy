/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** team_event
*/

#include "gui_protocol.h"

void send_all_ressource_tile_start(server_t *server)
{
    tile_t *tile;
    char msg[128];

    for (int i = 0; i < server->config.map.height; i++) {
        for (int j = 0; j < server->config.map.width; j++) {
            tile = &server->config.map.tiles[i][j];
            snprintf(msg, sizeof(msg),
                "bct %d %d %d %d %d %d %d %d %d\n",
                i, j,
                tile->resources[FOOD],
                tile->resources[LINEMATE],
                tile->resources[DERAUMERE],
                tile->resources[SIBUR],
                tile->resources[MENDIANE],
                tile->resources[PHIRAS],
                tile->resources[THYSTAME]);
            send_to_last_gui(server, msg);
        }
    }
}
