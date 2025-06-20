/*
** EPITECH PROJECT, 2025
** Server
** File description:
** process_pending_connections
*/

#include "server.h"
#include "gui_protocol.h"
#include "client_management.h"
#include "tool.h"

static void unlink_connection(pending_connection_t *prev,
    pending_connection_t *current, server_t *server)
{
    if (prev)
        prev->next = current->next;
    else
        server->pending_connections = current->next;
    free(current);
}

static void remove_pending_connection(server_t *server,
    pending_connection_t *to_remove)
{
    pending_connection_t *current = server->pending_connections;
    pending_connection_t *prev = NULL;

    while (current) {
        if (current == to_remove) {
            unlink_connection(prev, current, server);
            return;
        }
        prev = current;
        current = current->next;
    }
}

static void handle_player_setup(server_t *server,
    pending_connection_t *pending,
    char *buffer)
{
    if (!setup_player_client(server, pending->fd, buffer)) {
        send(pending->fd, "ko\n", 3, 0);
        close(pending->fd);
    }
}

static void handle_team_response(server_t *server,
    pending_connection_t *pending,
    char *buffer)
{
    if (strncmp(buffer, "GRAPHIC", 7) == 0)
        setup_gui_client(server, pending->fd);
    else
        handle_player_setup(server, pending, buffer);
    remove_pending_connection(server, pending);
}

static void clean_buffer(char *buffer)
{
    for (int i = 0; buffer[i]; i++) {
        if (buffer[i] == '\n' || buffer[i] == '\r') {
            buffer[i] = '\0';
            break;
        }
    }
}

static void process_single_connection(server_t *server,
    pending_connection_t *current)
{
    char buffer[BUFFER_SIZE] = {0};
    int bytes;

    bytes = recv(current->fd, buffer, sizeof(buffer) - 1, MSG_DONTWAIT);
    if (bytes <= 0)
        return;
    buffer[bytes] = '\0';
    clean_buffer(buffer);
    handle_team_response(server, current, buffer);
    if (verify_if_game_can_start(server) && server->config.state == START)
        start_game(server);
}

void process_pending_connections(server_t *server)
{
    pending_connection_t *current = server->pending_connections;
    pending_connection_t *next;

    while (current) {
        next = current->next;
        process_single_connection(server, current);
        current = next;
    }
}
