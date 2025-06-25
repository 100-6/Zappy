/*
** EPITECH PROJECT, 2025
** Server
** File description:
** look_command
*/

#include "player_cmd.h"
#include "direction.h"
#include "look_utils.h"

void cmd_look(server_t *server, player_client_t *player, char **args)
{
    char response[1024] = "";
    int level = player->level;
    look_data_t data;

    (void)args;
    strcat(response, "[ ");
    add_current_tile_content(server, player, response);
    data.server = server;
    data.player = player;
    data.response = response;
    for (int distance = 1; distance <= level; distance++) {
        data.distance = distance;
        process_distance_range(&data);
    }
    strcat(response, " ]\n");
    send(player->base.fd, response, strlen(response), 0);
}
