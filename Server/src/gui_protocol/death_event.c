/*
** EPITECH PROJECT, 2025
** Server
** File description:
** death_event
*/

#include "gui_protocol.h"

void send_gui_player_death(server_t *server, int player_id)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "pdi #%d\n", player_id);
    send_to_all_gui(server, msg);
}
