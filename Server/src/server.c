/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** server
*/

#include "server.h"

static void update_pollfds(server_t *server, struct pollfd *pollfds)
{
    pollfds[0].fd = server->socket_fd;
    pollfds[0].events = POLLIN;

    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i] == NULL)
            continue;
        pollfds[i + 1] = server->clients[i]->pollfd;
    }
}

static void poll_events(server_t *server, int index)
{
    if (index == 0) {
        handle_new_connection(server);
    } else {
        handle_client_message(server, index - 1);
    }
}

static void handle_poll_events(server_t *server, struct pollfd *pollfds)
{
    for (int i = 0; i <= server->nb_clients; i++) {
        if (pollfds[i].revents & POLLIN) {
            poll_events(server, i);
        }
    }
}

int run_server(server_t *server)
{
    struct pollfd pollfds[MAX_CLIENTS + 1];
    int result;

    while (1) {
        update_pollfds(server, pollfds);
        result = poll(pollfds, server->nb_clients + 1, -1);
        if (result == -1) {
            perror("poll");
            return -1;
        }
        handle_poll_events(server, pollfds);
    }
    return 0;
}
