/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_bct
*/

#include "server.h"

static void send_tile_content(server_t *server,
    gui_client_t *client, int x, int y)
{
    char response[128];
    tile_t *tile = &server->config.map.tiles[y][x];

    snprintf(response, sizeof(response),
        "bct %d %d %d %d %d %d %d %d %d\n",
        x, y,
        tile->resources[FOOD],
        tile->resources[LINEMATE],
        tile->resources[DERAUMERE],
        tile->resources[SIBUR],
        tile->resources[MENDIANE],
        tile->resources[PHIRAS],
        tile->resources[THYSTAME]);
    send(client->base.fd, response, strlen(response), 0);
}

void cmd_bct(server_t *server, gui_client_t *client, char **args)
{
    int x;
    int y;

    if (!args[1] || !args[2]) {
        send(client->base.fd, "sbp\n", 4, 0);
        return;
    }
    x = atoi(args[1]);
    y = atoi(args[2]);
    if (x < 0 || x >= server->config.width ||
        y < 0 || y >= server->config.map.height) {
        send(client->base.fd, "sbp\n", 4, 0);
        return;
    }
    send_tile_content(server, client, x, y);
}
