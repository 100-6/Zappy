/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** time_unit_event
*/

#include "gui_protocol.h"

void send_frequency_start(server_t *server)
{
    char msg[32];

    snprintf(msg, sizeof(msg), "sgt %d\n", server->config.freq);
    send_to_last_gui(server, msg);
    printf("Time unit sent to GUI\n");
}
