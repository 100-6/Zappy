/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** cmd_plv
*/

#include "gui_cmd.h"

static bool send_player_level(server_t *server,
    gui_client_t *client, int target_id)
{
    player_client_t *player = NULL;
    char msg[128];

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *) server->clients[i];
        if (player->base.id == target_id) {
            snprintf(msg, sizeof(msg), "plv #%d %d\n",
                player->base.id, player->level);
            send(client->base.fd, msg, strlen(msg), 0);
            printf("Level of player #%d sent\n", player->base.id);
            return true;
        }
    }
    return false;
}

void cmd_plv(server_t *server, gui_client_t *client, char **args)
{
    int target_id = -1;

    if (!args[1] || args[1][0] != '#') {
        send(client->base.fd, "sbp\n", 4, 0);
        return;
    }
    target_id = atoi(args[1] + 1);
    if (!send_player_level(server, client, target_id))
        send(client->base.fd, "sbp\n", 4, 0);
}
