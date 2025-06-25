/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** incantation
*/

#include "incantation.h"
#include "gui_protocol.h"

static bool check_tile_resources(server_t *server, player_client_t *player,
    const elevation_requirements_t *req)
{
    tile_t *tile = &server->config.map.tiles[player->y][player->x];

    return (tile->resources[LINEMATE] >= req->linemate &&
            tile->resources[DERAUMERE] >= req->deraumere &&
            tile->resources[SIBUR] >= req->sibur &&
            tile->resources[MENDIANE] >= req->mendiane &&
            tile->resources[PHIRAS] >= req->phiras &&
            tile->resources[THYSTAME] >= req->thystame);
}

static int count_players_same_level_tile(server_t *server,
    player_client_t *player)
{
    int count = 0;
    player_client_t *other = NULL;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        other = (player_client_t *)server->clients[i];
        if (other->x == player->x && other->y == player->y &&
            other->level == player->level)
            count++;
    }
    return count;
}

static void consume_tile_resources(server_t *server, player_client_t *player,
    const elevation_requirements_t *req)
{
    tile_t *tile = &server->config.map.tiles[player->y][player->x];

    tile->resources[LINEMATE] -= req->linemate;
    tile->resources[DERAUMERE] -= req->deraumere;
    tile->resources[SIBUR] -= req->sibur;
    tile->resources[MENDIANE] -= req->mendiane;
    tile->resources[PHIRAS] -= req->phiras;
    tile->resources[THYSTAME] -= req->thystame;
}

static void collect_incantation_players(server_t *server,
    player_client_t *player,
    incantation_start_t *incantation)
{
    player_client_t *other = NULL;
    int player_idx = 0;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        other = (player_client_t *)server->clients[i];
        if (other->x == player->x && other->y == player->y &&
            other->level == player->level) {
            incantation->players[player_idx] = other->base.id;
            player_idx++;
        }
    }
    incantation->nb_players = player_idx;
}

static void level_up_players(server_t *server, player_client_t *player,
    int original_level)
{
    player_client_t *other = NULL;
    char response[64];

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        other = (player_client_t *)server->clients[i];
        if (other->x == player->x && other->y == player->y &&
            other->level == original_level) {
            other->level++;
            snprintf(response, sizeof(response),
                "Elevation underway\nCurrent level: %d\n", other->level);
            send(other->base.fd, response, strlen(response), 0);
            send_gui_player_level(server, other);
        }
    }
}

static void send_incantation_failure(server_t *server, player_client_t *player)
{
    incantation_end_t end = {0};

    end.x = player->x;
    end.y = player->y;
    end.result = 0;
    send_gui_incantation_end(server, &end);
}

static void send_incantation_success(server_t *server, player_client_t *player)
{
    incantation_end_t end = {0};

    end.x = player->x;
    end.y = player->y;
    end.result = 1;
    send_gui_incantation_end(server, &end);
}

static bool check_elevation_requirements(server_t *server,
    player_client_t *player)
{
    const elevation_requirements_t *req = NULL;
    int nb_players_on_tile = 0;

    if (player->level > 7)
        return false;
    req = &elevation_table[player->level - 1];
    if (!check_tile_resources(server, player, req))
        return false;
    nb_players_on_tile = count_players_same_level_tile(server, player);
    return (nb_players_on_tile >= req->nb_players);
}

bool start_incantation(server_t *server, player_client_t *player)
{
    incantation_start_t incantation = {0};

    if (!check_elevation_requirements(server, player))
        return false;
    incantation.x = player->x;
    incantation.y = player->y;
    incantation.level = player->level;
    incantation.players = malloc(sizeof(int) * 10);
    collect_incantation_players(server, player, &incantation);
    send_gui_incantation_start(server, &incantation);
    free(incantation.players);
    return true;
}

void complete_incantation(server_t *server, player_client_t *player)
{
    const elevation_requirements_t *req = &elevation_table[player->level - 1];
    int original_level = player->level;

    consume_tile_resources(server, player, req);
    level_up_players(server, player, original_level);
    send_incantation_success(server, player);
    if (check_game_end(server)) {
        send_game_end(server);
        server->game_ended = true;
    }
}
