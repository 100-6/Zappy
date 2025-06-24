/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** gui_mct
*/

#include "server.h"

void cmd_mct(server_t *server, gui_client_t *client, char **args)
{
    tile_t *tile;
    char msg[128];

    (void)args;
    for (int i = 0; i < server->config.map.height; i++) {
        for (int j = 0; j < server->config.map.width; j++) {
            tile = &server->config.map.tiles[i][j];
            snprintf(msg, sizeof(msg),
                "bct %d %d %d %d %d %d %d %d %d\n",
                j, i,
                tile->resources[FOOD],
                tile->resources[LINEMATE],
                tile->resources[DERAUMERE],
                tile->resources[SIBUR],
                tile->resources[MENDIANE],
                tile->resources[PHIRAS],
                tile->resources[THYSTAME]);
            send(client->base.fd, msg, strlen(msg), 0);
        }
    }
}
