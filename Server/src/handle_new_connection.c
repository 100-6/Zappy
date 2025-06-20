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

int handle_new_connection(server_t *server)
{
    int new_fd;
    char buffer[BUFFER_SIZE] = {0};

    if (accept_connection(server, &new_fd) == -1)
        return -1;
    send(new_fd, "WELCOME\n", 8, 0);
    recv(new_fd, buffer, sizeof(buffer) - 1, 0);
    if (strncmp(buffer, "GRAPHIC", 7) == 0) {
        setup_gui_client(server, new_fd);
    } else {
        if (!setup_player_client(server, new_fd, buffer)) {
            send(new_fd, "ko\n", 3, 0);
            close(new_fd);
        }
    }
    if (verify_if_game_can_start(server) &&
    server->config.state == START)
        start_game(server);
    return 0;
}
