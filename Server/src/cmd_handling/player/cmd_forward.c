/*
** EPITECH PROJECT, 2025
** Server
** File description:
** forward_command
*/

#include "player_cmd.h"
#include "gui_protocol.h"

void cmd_forward(server_t *server, player_client_t *player, char **args)
{
    (void)args;
    switch (player->orientation) {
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
    send(player->base.fd, "ok\n", 3, 0);
    printf("Le client à avancé\n");
    send_gui_player_position(server, player);
}
