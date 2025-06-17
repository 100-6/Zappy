/*
** EPITECH PROJECT, 2025
** Server
** File description:
** eject_command
*/

#include "player_cmd.h"
#include "gui_protocol.h"
#include "direction.h"

static void eject_player(server_t *server, player_client_t *ejector,
    player_client_t *ejected)
{
    int opposite_dir = get_opposite_direction(ejector->orientation);
    char response[32];

    move_player_in_direction(ejected, ejector->orientation, server);
    snprintf(response, sizeof(response), "eject: %d\n", opposite_dir);
    send(ejected->base.fd, response, strlen(response), 0);
    send_gui_player_position(server, ejected);
}

void cmd_eject(server_t *server, player_client_t *player, char **args)
{
    bool ejected_someone = false;
    player_client_t *other = NULL;

    (void)args;
    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        other = (player_client_t *)server->clients[i];
        if (other->base.id != player->base.id &&
            other->x == player->x && other->y == player->y) {
            eject_player(server, player, other);
            ejected_someone = true;
        }
    }
    if (ejected_someone) {
        send_gui_player_expulsion(server, player);
        send(player->base.fd, "ok\n", 3, 0);
    } else {
        send(player->base.fd, "ko\n", 3, 0);
    }
}
