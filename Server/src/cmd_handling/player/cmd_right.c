/*
** EPITECH PROJECT, 2025
** Server
** File description:
** right_command
*/

#include "player_cmd.h"

void cmd_right(server_t *server, player_client_t *player, char **args)
{
    (void)server;
    (void)args;
    
    player->orientation = (player->orientation + 1) % 4;
    send(player->base.fd, "ok\n", 3, 0);
}