/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_sgt
*/

#include "server.h"

void cmd_sgt(server_t *server, gui_client_t *client, char **args)
{
    char response[32];

    (void)args;
    snprintf(response, sizeof(response), "sgt %d\n", server->config.freq);
    send(client->base.fd, response, strlen(response), 0);
}
