/*
** EPITECH PROJECT, 2025
** Server
** File description:
** cmd_tna
*/

#include "server.h"

void cmd_tna(server_t *server, gui_client_t *client, char **args)
{
    char msg[128];

    (void)args;
    for (int i = 0; i < server->config.nb_teams; i++) {
        snprintf(msg, sizeof(msg), "tna %s\n", server->config.teams[i]);
        send(client->base.fd, msg, strlen(msg), 0);
    }
    printf("Name of all the teams sent to GUI\n");
}
