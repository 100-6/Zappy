/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** server
*/

#include "server.h"

int init_server(server_t *server)
{
    int opt = 1;

    server->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->socket_fd == -1) {
        perror("socket");
        return -1;
    }

    if (setsockopt(server->socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        close(server->socket_fd);
        return -1;
    }

    server->address.sin_family = AF_INET;
    server->address.sin_addr.s_addr = INADDR_ANY;
    server->address.sin_port = htons(server->config.port);

    if (bind(server->socket_fd, (struct sockaddr*)&server->address, sizeof(server->address)) == -1) {
        perror("bind");
        close(server->socket_fd);
        return -1;
    }

    if (listen(server->socket_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        close(server->socket_fd);
        return -1;
    }

    server->nb_clients = 0;  // 0 clients au départ

    printf("Serveur en écoute sur le port %d...\n", server->config.port);
    return 0;
}

int handle_new_connection(server_t *server, client_t *client)
{
    int new_socket;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char welcome_msg[] = "WELCOME\n";

    new_socket = accept(server->socket_fd, (struct sockaddr*)&client_addr, &client_len);
    if (new_socket == -1) {
        perror("accept");
        return -1;
    }

    if (server->nb_clients >= MAX_CLIENTS) {
        close(new_socket);
        fprintf(stderr, "Max clients atteint, fermeture fd=%d\n", new_socket);
        return -1;
    }

    client[server->nb_clients].pollfds.fd = new_socket;
    client[server->nb_clients].pollfds.events = POLLIN;
    client[server->nb_clients].pollfds.revents = 0;
    server->nb_clients++;

    if (send(new_socket, welcome_msg, strlen(welcome_msg), 0) == -1)
        perror("send");

    printf("Nouveau client connecté (fd: %d)\n", new_socket);
    return 0;
}

int handle_client_message(server_t *server, client_t *client, int client_index)
{
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int client_fd = client[client_index].pollfds.fd;

    bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received <= 0) {
        if (bytes_received == 0)
            printf("Client déconnecté (fd: %d)\n", client_fd);
        else
            perror("recv");

        close(client_fd);
        // Décaler les clients suivants
        for (int i = client_index; i < server->nb_clients - 1; i++)
            client[i].pollfds = client[i + 1].pollfds;
        server->nb_clients--;
        return -1;
    }

    buffer[bytes_received] = '\0';
    printf("Reçu de fd=%d: %s", client_fd, buffer);

    if (strncmp(buffer, "GRAPHIC", 7) == 0)
        printf("GUI client détecté\n");
    else {
        for (int i = 0; i < server->config.nb_teams; i++) {
            if (strncmp(buffer, server->config.teams[i], strlen(server->config.teams[i])) == 0) {
                char response[50];
                snprintf(response, sizeof(response), "%d\n%d %d\n",
                         server->config.clients_nb, server->config.width, server->config.height);
                send(client_fd, response, strlen(response), 0);
                printf("Team %s authentifiée\n", server->config.teams[i]);
                return 0;
            }
        }
        send(client_fd, "ko\n", 3, 0);
    }

    return 0;
}

int run_server(server_t *server, client_t *client)
{
    int poll_result;
    struct pollfd pollfds[MAX_CLIENTS + 1];

    while (1) {
        // Construire pollfds[]
        pollfds[0].fd = server->socket_fd;
        pollfds[0].events = POLLIN;
        pollfds[0].revents = 0;

        for (int i = 0; i < server->nb_clients; i++) {
            pollfds[i + 1] = client[i].pollfds;
        }

        poll_result = poll(pollfds, server->nb_clients + 1, -1);

        if (poll_result == -1) {
            perror("poll");
            return -1;
        }

        for (int i = 0; i < server->nb_clients + 1; i++) {
            if (pollfds[i].revents & POLLIN) {
                if (i == 0)
                    handle_new_connection(server, client);
                else
                    handle_client_message(server, client, i - 1);
            }
        }
    }

    close(server->socket_fd);
    return 0;
}
