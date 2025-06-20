/*
** EPITECH PROJECT, 2025
** Server
** File description:
** level_event
*/

#include "gui_protocol.h"

void send_gui_player_level(server_t *server, player_client_t *player)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "plv #%d %d\n",
        player->base.id, player->level);
    send_to_all_gui(server, msg);
}
