/*
** EPITECH PROJECT, 2025
** Server
** File description:
** connection_event
*/

#include "gui_protocol.h"

void send_gui_player_connection(server_t *server, player_client_t *player)
{
    char msg[256];

    snprintf(msg, sizeof(msg), "pnw #%d %d %d %d %d %s\n",
        player->base.id, player->x, player->y, player->orientation + 1,
        player->level, player->team_name);
    send_to_all_gui(server, msg);
}
