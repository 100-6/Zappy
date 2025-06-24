/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** server
*/

#include "server.h"
#include "tool.h"
#include <sys/time.h>

static void update_pollfds_with_stdin(server_t *server, struct pollfd *pollfds)
{
    int i;

    pollfds[0].fd = STDIN_FILENO;
    pollfds[0].events = POLLIN;
    pollfds[0].revents = 0;
    pollfds[1].fd = server->socket_fd;
    pollfds[1].events = POLLIN;
    pollfds[1].revents = 0;
    for (i = 0; i < server->nb_clients; i++)
        pollfds[i + 2] = server->clients[i]->pollfd;
    for (i = server->nb_clients + 2; i < MAX_CLIENTS + 2; i++) {
        pollfds[i].fd = -1;
        pollfds[i].events = 0;
        pollfds[i].revents = 0;
    }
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

static void handle_client_events(server_t *server,
    struct pollfd *pollfds, int client_count)
{
    for (int i = 0; i < client_count; i++) {
        if (server->clients[i] && pollfds[i + 2].revents & POLLIN)
            handle_client_message(server, i);
    }
}

static long time_diff_ms(struct timeval *start, struct timeval *end)
{
    return (end->tv_sec - start->tv_sec) * 1000 +
        (end->tv_usec - start->tv_usec) / 1000;
}

static bool handle_tick_if_needed(struct timeval *last_tick,
    int tick_duration_ms, server_t *server)
{
    struct timeval now;

    gettimeofday(&now, NULL);
    if (time_diff_ms(last_tick, &now) >= tick_duration_ms) {
        //printf("Tick %d\n", server->tick);
        process_pending_connections(server);
        process_player_actions(server);
        process_player_life_consumption(server);
        if (server->tick % SPAWN_INTERVAL == 0)
            spawn_resources(server);
        server->tick++;
        *last_tick = now;
        return true;
    }
    return false;
}

static int handle_poll_and_tick(server_t *server, struct pollfd *pollfds,
    struct timeval *last_tick, int tick_duration_ms)
{
    int result;

    update_pollfds_with_stdin(server, pollfds);
    result = poll(pollfds, server->nb_clients + 2, tick_duration_ms);
    if (result == -1) {
        perror("poll");
        return -1;
    }
    handle_tick_if_needed(last_tick, tick_duration_ms, server);
    if (pollfds[0].revents & POLLIN && handle_stdin_exit())
        server->game_ended = true;
    if (pollfds[1].revents & POLLIN)
        handle_new_connection(server);
    handle_client_events(server, pollfds, server->nb_clients);
    return 0;
}

int run_server(server_t *server)
{
    struct pollfd pollfds[MAX_CLIENTS + 2];
    struct timeval last_tick;
    int tick_duration_ms = 1000 / server->config.freq;
    int result = -1;

    gettimeofday(&last_tick, NULL);
    while (!server->game_ended) {
        result = handle_poll_and_tick(server, pollfds,
            &last_tick, tick_duration_ms);
        if (result == -1)
            return -1;
    }
    cleanup_server(server);
    return 0;
}
