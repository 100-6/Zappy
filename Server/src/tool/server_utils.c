/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** server_utils
*/

#include "server.h"
#include "tool.h"

void clear_player_action_queue(player_client_t *player)
{
    queued_action_t *action = player->action_queue;
    queued_action_t *next = NULL;

    while (action) {
        next = action->next;
        if (action->command)
            free(action->command);
        if (action->args)
            free_double_char(action->args);
        free(action);
        action = next;
    }
    player->action_queue = NULL;
}

static void free_pending_connections(server_t *server)
{
    pending_connection_t *current = server->pending_connections;
    pending_connection_t *next;

    while (current) {
        next = current->next;
        close(current->fd);
        free(current);
        current = next;
    }
    server->pending_connections = NULL;
}

void cleanup_server(server_t *server)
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
    free_pending_connections(server);
    close(server->socket_fd);
    destroy_map(&server->config.map);
    free_eggs(&server->config.eggs, server);
    printf("Serveur fermé proprement.\n");
}

static void pop_action_queue(server_t *srv, player_client_t *player)
{
    queued_action_t *done = NULL;

    if (!player->action_queue || player->action_queue->remaining_ticks > 0)
        return;
    player->action_queue->handler(srv, player, player->action_queue->args);
    done = player->action_queue;
    player->action_queue = done->next;
    if (done->command)
        free(done->command);
    if (done->args)
        free_double_char(done->args);
    free(done);
}

void process_player_actions(server_t *srv)
{
    player_client_t *player = NULL;

    for (int i = 0; i < srv->nb_clients; i++) {
        if (!srv->clients[i] || srv->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *)srv->clients[i];
        if (!player->is_alive) {
            clear_player_action_queue(player);
            continue;
        }
        if (player->action_queue) {
            player->action_queue->remaining_ticks--;
            pop_action_queue(srv, player);
        }
    }
}
