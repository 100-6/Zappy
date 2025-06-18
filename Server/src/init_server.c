/*
** EPITECH PROJECT, 2025
** Server
** File description:
** init_server
*/

#include "server.h"

static int create_socket(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd == -1)
        perror("socket");
    return fd;
}

static int set_socket_options(int fd)
{
    int opt = 1;

    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        return -1;
    }
    return 0;
}

static int bind_socket(int fd, struct sockaddr_in *addr, int port)
{
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = INADDR_ANY;
    addr->sin_port = htons(port);
    if (bind(fd, (struct sockaddr *)addr, sizeof(*addr)) == -1) {
        perror("bind");
        return -1;
    }
    return 0;
}

static int start_listening(int fd)
{
    if (listen(fd, MAX_CLIENTS) == -1) {
        perror("listen");
        return -1;
    }
    return 0;
}

int init_server(server_t *server)
{
    server->socket_fd = create_socket();
    if (server->socket_fd == -1)
        return -1;
    if (set_socket_options(server->socket_fd) == -1) {
        close(server->socket_fd);
        return -1;
    }
    if (bind_socket(server->socket_fd, &server->address,
                    server->config.port) == -1) {
        close(server->socket_fd);
        return -1;
    }
    if (start_listening(server->socket_fd) == -1) {
        close(server->socket_fd);
        return -1;
    }
    server->nb_clients = 0;
    for (int i = 0; i < server->config.nb_teams; i++)
        server->available_slots[i] = server->config.clients_nb;
    return 0;
}
