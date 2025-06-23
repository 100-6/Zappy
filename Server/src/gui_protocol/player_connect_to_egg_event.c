/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** player_connect_to_egg_event
*/

#include "gui_protocol.h"

void send_player_connect_to_egg_event(server_t *server, egg_t *egg)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "edi #%d\n",
        egg->id);
    send_to_all_gui(server, msg);
}
