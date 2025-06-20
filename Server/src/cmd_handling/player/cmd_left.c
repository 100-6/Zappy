/*
** EPITECH PROJECT, 2025
** Server
** File description:
** left_command
*/

#include "player_cmd.h"
#include "gui_protocol.h"

void cmd_left(server_t *server, player_client_t *player, char **args)
{
    (void)server;
    (void)args;
    player->orientation = (player->orientation - 1 + 4) % 4;
    send(player->base.fd, "ok\n", 3, 0);
    send_gui_player_position(server, player);
}
