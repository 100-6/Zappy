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

static void clear_player_action_queue(player_client_t *player)
{
    queued_action_t *action = player->action_queue;
    queued_action_t *next = NULL;

    while (action) {
        next = action->next;
        free(action->command);
        free_double_char(action->args);
        free(action);
        action = next;
    }
    player->action_queue = NULL;
}

static void cleanup_server(server_t *server)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i])
            continue;
        if (server->clients[i]->type == CLIENT_PLAYER)
            clear_player_action_queue((player_client_t *)server->clients[i]);
        close(server->clients[i]->fd);
        free(server->clients[i]);
        server->clients[i] = NULL;
    }
    close(server->socket_fd);
    destroy_map(&server->config.map);
    free_eggs(&server->config.eggs, server);
    printf("Serveur fermé proprement.\n");
}

static long time_diff_ms(struct timeval *start, struct timeval *end)
{
    return (end->tv_sec - start->tv_sec) * 1000 +
        (end->tv_usec - start->tv_usec) / 1000;
}

static void pop_action_queue(server_t *srv, player_client_t *player)
{
    queued_action_t *done = NULL;

    if (player->action_queue->remaining_ticks <= 0) {
        player->action_queue->handler(srv, player,
            player->action_queue->args);
        done = player->action_queue;
        player->action_queue = done->next;
        free(done->command);
        free_double_char(done->args);
        free(done);
    }
}

static void process_player_actions(server_t *srv)
{
    player_client_t *player = NULL;

    for (int i = 0; i < srv->nb_clients; i++) {
        if (!srv->clients[i] || srv->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *)srv->clients[i];
        if (player->action_queue && player->is_alive) {
            player->action_queue->remaining_ticks--;
            pop_action_queue(srv, player);
        }
    }
}

static bool handle_tick_if_needed(struct timeval *last_tick,
    int tick_duration_ms, server_t *server)
{
    static int time_past = 0;
    struct timeval now;

    gettimeofday(&now, NULL);
    if (time_diff_ms(last_tick, &now) >= tick_duration_ms) {
        process_player_actions(server);
        process_player_life_consumption(server);
        server->tick++;
        *last_tick = now;
        return true;
    }
    return false;
}

int run_server(server_t *server)
{
    struct pollfd pollfds[MAX_CLIENTS + 2];
    struct timeval last_tick;
    int result;
    int tick_duration_ms = 1000 / server->config.freq;

    gettimeofday(&last_tick, NULL);
    while (!server->game_ended) {
        update_pollfds_with_stdin(server, pollfds);
        result = poll(pollfds, server->nb_clients + 2, tick_duration_ms);
        if (result == -1) {
            perror("poll");
            return -1;
        }
        handle_tick_if_needed(&last_tick, tick_duration_ms, server);
        if (pollfds[0].revents & POLLIN && handle_stdin_exit())
            break;
        handle_socket_events(server, pollfds, server->nb_clients);
    }
    cleanup_server(server);
    return 0;
}
