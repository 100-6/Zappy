/*
** EPITECH PROJECT, 2025
** Server
** File description:
** position_event
*/

#include "gui_protocol.h"

void send_gui_player_position(server_t *server, player_client_t *player)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "ppo #%d %d %d %d\n",
        player->base.id, player->x, player->y, player->orientation + 1);
    send_to_all_gui(server, msg);
}
