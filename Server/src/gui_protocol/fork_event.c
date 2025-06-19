/*
** EPITECH PROJECT, 2025
** Server
** File description:
** fork_event
*/

#include "gui_protocol.h"

void send_gui_player_fork(server_t *server, player_client_t *player)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "pfk #%d\n", player->base.id);
    send_to_all_gui(server, msg);
}
