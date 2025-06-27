/*
** EPITECH PROJECT, 2025
** Server
** File description:
** handle_client_message
*/

#include "server.h"
#include "tool.h"
#include "gui_cmd.h"
#include "player_cmd.h"
#include "gui_protocol.h"

static int handle_disconnection(server_t *server, int index)
{
    client_base_t *client = server->clients[index];
    player_client_t *player = NULL;

    if (client->type == CLIENT_PLAYER) {
        player = (player_client_t *)client;
        clear_player_action_queue(player);
        server->available_slots[player->team_index]++;
        send_gui_player_death(server, player->base.id);
    }
    printf("Client [%d] déconnecté.\n", client->fd);
    close(client->fd);
    free(client);
    for (int j = index; j < server->nb_clients - 1; j++)
        server->clients[j] = server->clients[j + 1];
    server->clients[server->nb_clients - 1] = NULL;
    server->nb_clients--;
    return -1;
}

static void clear_buffer(char *buffer)
{
    for (int i = 0; buffer[i] != '\0'; ++i) {
        if (buffer[i] == '\n' || buffer[i] == '\r') {
            buffer[i] = '\0';
            break;
        }
    }
}

static void dispatch_client_command(server_t *server,
    client_base_t *client, char *buffer)
{
    char **arg = my_str_to_word_array(buffer, ' ', DELETE_ALL_SPACE);

    if (!arg)
        return;
    switch (client->type) {
        case CLIENT_GUI:
            printf("GUI: |%s|\n", buffer);
            handle_gui_command(server, (gui_client_t *)client, arg);
            free_double_char(arg);
            break;
        case CLIENT_PLAYER:
            printf("Player[%d]: |%s|\n", client->id, buffer);
            handle_player_command(server, (player_client_t *)client, arg);
            break;
        default:
            free_double_char(arg);
            break;
    }
}

int handle_client_message(server_t *server, int index)
{
    client_base_t *client = server->clients[index];
    char buffer[BUFFER_SIZE];
    int bytes;

    if (!client)
        return -1;
    bytes = recv(client->fd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes <= 0)
        return handle_disconnection(server, index);
    buffer[bytes] = '\0';
    clear_buffer(buffer);
    dispatch_client_command(server, client, buffer);
    return 0;
}
