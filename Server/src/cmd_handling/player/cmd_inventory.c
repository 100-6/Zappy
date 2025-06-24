/*
** EPITECH PROJECT, 2025
** Server
** File description:
** inventory_command
*/

#include "player_cmd.h"
#include "gui_protocol.h"

void cmd_inventory(server_t *server, player_client_t *player, char **args)
{
    char response[256];

    (void)server;
    (void)args;
    snprintf(response, sizeof(response),
        "[food %d, linemate %d, deraumere %d, sibur %d,"
        " mendiane %d, phiras %d, thystame %d]\n",
        player->inventory[0], player->inventory[1], player->inventory[2],
        player->inventory[3], player->inventory[4], player->inventory[5],
        player->inventory[6]);
    send(player->base.fd, response, strlen(response), 0);
    send_gui_player_inventory(server, player);
}
