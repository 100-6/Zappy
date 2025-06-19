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
    char response[64];

    (void)args;
    if (!start_incantation(server, player)) {
        send(player->base.fd, "ko\n", 3, 0);
        return;
    }
    complete_incantation(server, player);
    snprintf(response, sizeof(response),
        "Elevation underway\nCurrent level: %d\n",
        player->level);
    send(player->base.fd, response, strlen(response), 0);
}
