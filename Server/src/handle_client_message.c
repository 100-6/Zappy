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
#include "dynamic_buffer.h"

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

static void clean_buffer_content(char *buffer)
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

static int process_received_data(server_t *server, int index,
    dynamic_buffer_t *buffer)
{
    if (buffer->size == 0)
        return 0;
    clean_buffer_content(buffer->data);
    dispatch_client_command(server, server->clients[index], buffer->data);
    return 0;
}

int handle_client_message(server_t *server, int index)
{
    client_base_t *client = server->clients[index];
    dynamic_buffer_t *buffer = NULL;
    int bytes;

    if (!client)
        return -1;
    buffer = create_dynamic_buffer();
    if (!buffer)
        return -1;
    bytes = read_from_socket(client->fd, buffer);
    if (bytes <= 0) {
        destroy_dynamic_buffer(buffer);
        return handle_disconnection(server, index);
    }
    process_received_data(server, index, buffer);
    destroy_dynamic_buffer(buffer);
    return 0;
}
