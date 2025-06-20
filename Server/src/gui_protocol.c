/*
** EPITECH PROJECT, 2025
** Server
** File description:
** gui_protocol
*/

#include "gui_protocol.h"

void send_to_all_gui(server_t *server, const char *message)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i] && server->clients[i]->type == CLIENT_GUI)
            send(server->clients[i]->fd, message, strlen(message), 0);
    }
}

void send_to_last_gui(server_t *server, const char *message)
{
    for (int i = server->nb_clients - 1; i >= 0; i--) {
        if (server->clients[i] && server->clients[i]->type == CLIENT_GUI) {
            send(server->clients[i]->fd, message, strlen(message), 0);
            break;
        }
    }
}
