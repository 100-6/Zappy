/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_look
*/

/*
** EPITECH PROJECT, 2025
** Server
** File description:
** look_command
*/

#include "player_cmd.h"
#include "direction.h"
#include "look_utils.h"

void build_look_response(server_t *server, player_client_t *player,
    char *response)
{
    int view_distance = player->level;

    strcat(response, "[");
    for (int distance = 0; distance <= view_distance; distance++)
        process_distance_range(server, player, response, distance);
    strcat(response, "]\n");
}

void cmd_look(server_t *server, player_client_t *player, char **args)
{
    char response[2048] = {0};

    (void)args;
    build_look_response(server, player, response);
    send(player->base.fd, response, strlen(response), 0);
}
