/*
** EPITECH PROJECT, 2025
** Server
** File description:
** expulsion_event
*/

#include "gui_protocol.h"

void send_eggs_laid(server_t *server, egg_t *egg)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "enw #%d #%d %d %d\n",
        egg->id, egg->id_player,
        egg->x, egg->y);
    send_to_all_gui(server, msg);
}
