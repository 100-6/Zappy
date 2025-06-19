/*
** EPITECH PROJECT, 2025
** Server
** File description:
** game_end
*/

#include "server.h"
#include "gui_protocol.h"

static int count_level_8_players_in_team(server_t *server, int team_index)
{
    int count = 0;
    player_client_t *player = NULL;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *)server->clients[i];
        if (player->team_index == team_index && player->level >= 8)
            count++;
    }
    return count;
}

bool check_game_end(server_t *server)
{
    for (int i = 0; i < server->config.nb_teams; i++) {
        if (count_level_8_players_in_team(server, i) >= 6)
            return true;
    }
    return false;
}

void send_game_end(server_t *server)
{
    char msg[128];

    for (int i = 0; i < server->config.nb_teams; i++) {
        if (count_level_8_players_in_team(server, i) >= 6) {
            snprintf(msg, sizeof(msg), "seg %s\n", server->config.teams[i]);
            send_to_all_gui(server, msg);
            printf("Game ended, team %s won!\n", server->config.teams[i]);
            return;
        }
    }
}
