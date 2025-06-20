/*
** EPITECH PROJECT, 2025
** Server
** File description:
** handle_new_connection
*/

#include "server.h"
#include "gui_protocol.h"
#include "client_management.h"
#include "tool.h"

static int accept_connection(server_t *server, int *new_fd)
{
    struct sockaddr_in cli_addr;
    socklen_t len = sizeof(cli_addr);

    *new_fd = accept(server->socket_fd, (struct sockaddr *)&cli_addr, &len);
    if (*new_fd == -1) {
        perror("accept");
        return -1;
    }
    if (server->nb_clients >= MAX_CLIENTS) {
        close(*new_fd);
        fprintf(stderr, "Max clients atteints. Connexion refusée.\n");
        return -1;
    }
    return 0;
}

static void add_pending_connection(server_t *server, int fd)
{
    pending_connection_t *new_pending = malloc(sizeof(pending_connection_t));

    if (!new_pending)
        return;
    new_pending->fd = fd;
    new_pending->next = server->pending_connections;
    server->pending_connections = new_pending;
}

int handle_new_connection(server_t *server)
{
    int new_fd;

    if (accept_connection(server, &new_fd) == -1)
        return -1;
    if (fcntl(new_fd, F_SETFL, O_NONBLOCK) == -1) {
        perror("fcntl");
        close(new_fd);
        return -1;
    }
    send(new_fd, "WELCOME\n", 8, 0);
    add_pending_connection(server, new_fd);
    return 0;
}
