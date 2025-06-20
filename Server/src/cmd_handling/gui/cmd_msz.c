/*
** EPITECH PROJECT, 2025
** Server
** File description:
** cmd_msz
*/

#include "server.h"

void cmd_msz(server_t *server, gui_client_t *client, char **args)
{
    char msg[128];

    (void)args;
    snprintf(msg, sizeof(msg), "msz %d %d\n",
        server->config.width, server->config.height);
    send(client->base.fd, msg, strlen(msg), 0);
    printf("Map size sent to GUI\n");
}
