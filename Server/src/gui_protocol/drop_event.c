/*
** EPITECH PROJECT, 2025
** Server
** File description:
** drop_event
*/

#include "gui_protocol.h"

void send_gui_resource_drop(server_t *server, player_client_t *player,
    int resource)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "pdr #%d %d\n", player->base.id, resource);
    send_to_all_gui(server, msg);
}
