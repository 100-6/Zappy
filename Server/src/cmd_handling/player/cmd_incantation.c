/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_incantation
*/

#include "player_cmd.h"
#include "incantation.h"

void cmd_incantation(server_t *server, player_client_t *player, char **args)
{
    (void)args;
    if (!start_incantation(server, player)) {
        send(player->base.fd, "ko\n", 3, 0);
        return;
    }
    complete_incantation(server, player);
}
