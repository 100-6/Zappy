/*
** EPITECH PROJECT, 2025
** Server
** File description:
** broadcast_event
*/

#include "gui_protocol.h"

void send_gui_player_broadcast(server_t *server, player_client_t *player,
    const char *message)
{
    char msg[512];

    snprintf(msg, sizeof(msg), "pbc #%d %s\n", player->base.id, message);
    send_to_all_gui(server, msg);
}
