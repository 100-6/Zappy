/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** server
*/

#include "server.h"

static void update_pollfds_with_stdin(server_t *server, struct pollfd *pollfds)
{
    pollfds[0].fd = STDIN_FILENO;
    pollfds[0].events = POLLIN;
    pollfds[0].revents = 0;
    pollfds[1].fd = server->socket_fd;
    pollfds[1].events = POLLIN;
    pollfds[1].revents = 0;
    for (int i = 0; i < server->nb_clients; i++)
        pollfds[i + 2] = server->clients[i]->pollfd;
}

static bool handle_stdin_exit(void)
{
    char buffer[64] = {0};

    if (fgets(buffer, sizeof(buffer), stdin)) {
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Arrêt du serveur demandé.\n");
            return true;
        }
    }
    return false;
}

static void handle_socket_events(server_t *server,
    struct pollfd *pollfds, int client_count)
{
    if (pollfds[1].revents & POLLIN)
        handle_new_connection(server);
    for (int i = 0; i < client_count; i++) {
        if (pollfds[i + 2].revents & POLLIN)
            handle_client_message(server, i);
    }
}

static void cleanup_server(server_t *server)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i])
            continue;
        close(server->clients[i]->fd);
        free(server->clients[i]);
        server->clients[i] = NULL;
    }
    close(server->socket_fd);
    destroy_map(&server->config.map);
    printf("Serveur fermé proprement.\n");
}

int run_server(server_t *server)
{
    struct pollfd pollfds[MAX_CLIENTS + 2];
    int result;
    int client_count_snapshot = server->nb_clients;

    while (1) {
        update_pollfds_with_stdin(server, pollfds);
        client_count_snapshot = server->nb_clients;
        result = poll(pollfds, client_count_snapshot + 2, -1);
        if (result == -1) {
            perror("poll");
            return -1;
        }
        if (pollfds[0].revents & POLLIN && handle_stdin_exit())
            break;
        handle_socket_events(server, pollfds, client_count_snapshot);
    }
    cleanup_server(server);
    return 0;
}
