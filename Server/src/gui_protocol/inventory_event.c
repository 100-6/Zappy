/*
** EPITECH PROJECT, 2025
** Server
** File description:
** inventory_event
*/

#include "gui_protocol.h"

void send_gui_player_inventory(server_t *server, player_client_t *player)
{
    char msg[256];

    snprintf(msg, sizeof(msg), "pin #%d %d %d %d %d %d %d %d %d %d\n",
        player->base.id, player->x, player->y,
        player->inventory[0], player->inventory[1], player->inventory[2],
        player->inventory[3], player->inventory[4], player->inventory[5],
        player->inventory[6]);
    send_to_all_gui(server, msg);
}
