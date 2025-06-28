/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_sst
*/

#include "server.h"

void cmd_sst(server_t *server, gui_client_t *client, char **args)
{
    char response[32];
    int new_freq;

    if (!args[1]) {
        send(client->base.fd, "sbp\n", 4, 0);
        return;
    }
    new_freq = atoi(args[1]);
    if (new_freq <= 0) {
        send(client->base.fd, "sbp\n", 4, 0);
        return;
    }
    server->config.freq = new_freq;
    server->config.tick_duration_ms = 1000 / server->config.freq;
    snprintf(response, sizeof(response), "sgt %d\n", server->config.freq);
    send(client->base.fd, response, strlen(response), 0);
}
