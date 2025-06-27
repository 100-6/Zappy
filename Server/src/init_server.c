/*
** EPITECH PROJECT, 2025
** Server
** File description:
** init_server
*/

#include "server.h"
#include "tool.h"
#include "resource_spawn.h"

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

static void init_eggs(server_t *server)
{
    egg_info_t info;

    server->config.eggs = NULL;
    for (int i = 0; i < server->config.nb_teams; i++) {
        for (int j = 0; j < server->available_slots[i]; j++) {
            info.id = get_next_egg_id();
            info.team_name = my_strdup(server->config.teams[i]);
            info.x = get_random(server->config.width - 1);
            info.y = get_random(server->config.height - 1);
            server->config.eggs = add_list_egg(server->config.eggs, info);
            printf("New eggs laid: %d\n", info.id);
            free(info.team_name);
        }
    }
}

static void init_data_server(server_t *server)
{
    server->nb_clients = 0;
    server->config.state = RUN;
    server->game_ended = false;
    server->tick = 0;
    server->pending_connections = NULL;
    init_eggs(server);
    spawn_initial_resources(server);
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
    for (int i = 0; i < server->config.nb_teams; i++)
        server->available_slots[i] = server->config.clients_nb;
    init_data_server(server);
    return 0;
}
