/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** team_event
*/

#include "gui_protocol.h"

void send_all_team_start(server_t *server)
{
    char msg[128];

    for (int i = 0; i < server->config.nb_teams; i++) {
        snprintf(msg, sizeof(msg), "tna %s\n", server->config.teams[i]);
        send_to_last_gui(server, msg);
    }
    printf("Name of all the teams sent to GUI\n");
}
