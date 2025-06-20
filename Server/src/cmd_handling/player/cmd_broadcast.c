/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_broadcast
*/

#include "player_cmd.h"
#include "gui_protocol.h"
#include "direction.h"

static void send_broadcast_to_player(server_t *server, player_client_t *sender,
    player_client_t *receiver, const char *message)
{
    int direction = calculate_direction(receiver, sender, server);
    int adjusted_direction = adjust_direction_for_orientation(direction,
        receiver->orientation);
    char response[512];

    snprintf(response, sizeof(response), "message %d, %s\n",
        adjusted_direction, message);
    send(receiver->base.fd, response, strlen(response), 0);
}

void cmd_broadcast(server_t *server, player_client_t *player, char **args)
{
    char msg[512] = "";
    int of = 0;

    if (!args[1]) {
        send(player->base.fd, "ko\n", 3, 0);
        return;
    }
    for (int i = 1; args[i] != NULL; i++) {
        if (i > 1)
            of += snprintf(msg + of, sizeof(msg) - of, " ");
        of += snprintf(msg + of, sizeof(msg) - of, "%s", args[i]);
    }
    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        send_broadcast_to_player(server, player,
            (player_client_t *)server->clients[i], msg);
    }
    send_gui_player_broadcast(server, player, msg);
    send(player->base.fd, "ok\n", 3, 0);
}
