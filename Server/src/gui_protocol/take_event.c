/*
** EPITECH PROJECT, 2025
** Server
** File description:
** take_event
*/

#include "gui_protocol.h"

void send_gui_resource_take(server_t *server, player_client_t *player,
    int resource)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "pgt #%d %d\n", player->base.id, resource);
    send_to_all_gui(server, msg);
}
