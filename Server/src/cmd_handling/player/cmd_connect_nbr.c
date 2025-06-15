/*
** EPITECH PROJECT, 2025
** Server
** File description:
** connect_nbr_command
*/

#include "player_cmd.h"

void cmd_connect_nbr(server_t *server, player_client_t *player, char **args)
{
    char response[32];
    
    (void)args;

    snprintf(response, sizeof(response), "%d\n", server->config.clients_nb);
    send(player->base.fd, response, strlen(response), 0);
}