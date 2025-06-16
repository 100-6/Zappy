/*
** EPITECH PROJECT, 2025
** Server
** File description:
** player_command
*/

#include "player_cmd.h"

void handle_player_command(server_t *server,
    player_client_t *player, char **args)
{
    for (int i = 0; player_commands[i].cmd != NULL; i++) {
        if (strcmp(args[0], player_commands[i].cmd) == 0) {
            player_commands[i].handler(server, player, args);
            return;
        }
    }
    dprintf(player->base.fd, PLAYER_CMD_UNKNOW);
}
