/*
** EPITECH PROJECT, 2025
** Server
** File description:
** incantation_event
*/

#include "gui_protocol.h"

void send_gui_incantation_start(server_t *server,
    incantation_start_t *incantation)
{
    char msg[512];
    int offset = 0;

    offset = snprintf(msg, sizeof(msg), "pic %d %d %d",
        incantation->x, incantation->y, incantation->level);
    for (int i = 0; i < incantation->nb_players; i++)
        offset += snprintf(msg + offset, sizeof(msg) - offset,
        " #%d", incantation->players[i]);
    snprintf(msg + offset, sizeof(msg) - offset, "\n");
    send_to_all_gui(server, msg);
}

void send_gui_incantation_end(server_t *server,
    incantation_end_t *incantation)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "pie %d %d %d\n",
        incantation->x, incantation->y, incantation->result);
    send_to_all_gui(server, msg);
}
