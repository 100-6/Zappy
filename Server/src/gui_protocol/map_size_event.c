/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** team_event
*/

#include "gui_protocol.h"

void send_map_size_start(server_t *server)
{
    char msg[128];

    snprintf(msg, sizeof(msg), "msz %d %d\n",
        server->config.width, server->config.height);
    send_to_last_gui(server, msg);
    printf("Map size sent to GUI\n");
}
