/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** look_utils
*/

#include "player_cmd.h"
#include "direction.h"
#include "look_utils.h"
#include "look_position.h"

static const char *get_resource_name(int resource_type)
{
    switch (resource_type) {
        case FOOD:
            return "food";
        case LINEMATE:
            return "linemate";
        case DERAUMERE:
            return "deraumere";
        case SIBUR:
            return "sibur";
        case MENDIANE:
            return "mendiane";
        case PHIRAS:
            return "phiras";
        case THYSTAME:
            return "thystame";
    }
    return "";
}

static void add_single_resource(char *response, int resource_type)
{
    strcat(response, " ");
    strcat(response, get_resource_name(resource_type));
}

static void add_resources_to_response(tile_t *tile, char *response)
{
    for (int i = 0; i < RESOURCE_TYPE_COUNT; i++) {
        for (int j = 0; j < tile->resources[i]; j++)
            add_single_resource(response, i);
    }
}

static void add_players_to_response(server_t *server, position_t pos,
    player_client_t *current_player, char *response)
{
    player_client_t *other = NULL;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        other = (player_client_t *)server->clients[i];
        if (other->x == pos.x && other->y == pos.y &&
            other->base.id != current_player->base.id)
            strcat(response, " player");
    }
}

static bool validate_look_data(look_data_t *d)
{
    if (!d || !d->server || !d->player || !d->response)
        return false;
    if (!d->server->config.map.tiles)
        return false;
    return true;
}

static bool is_position_valid(look_data_t *d, int x, int y)
{
    if (x < 0 || x >= d->server->config.width
        || y < 0 || y >= d->server->config.height)
        return false;
    if (!d->server->config.map.tiles[y])
        return false;
    return true;
}

static void process_single_tile(look_data_t *d, position_t pos)
{
    tile_t *tile = &d->server->config.map.tiles[pos.y][pos.x];

    strcat(d->response, ",");
    add_resources_to_response(tile, d->response);
    add_players_to_response(d->server, pos, d->player, d->response);
}

void process_distance_range(look_data_t *d)
{
    int start_x = d->player->x;
    int start_y = d->player->y;
    int x;
    int y;
    position_t pos;

    if (!validate_look_data(d))
        return;
    for (int offset = -d->distance; offset <= d->distance; offset++) {
        x = start_x;
        y = start_y;
        calculate_position_by_orientation(d, &x, &y, offset);
        pos.x = x;
        pos.y = y;
        if (!is_position_valid(d, x, y))
            continue;
        process_single_tile(d, pos);
    }
}

void add_current_tile_content(server_t *server,
    player_client_t *player, char *response)
{
    int x = player->x;
    int y = player->y;
    tile_t *tile = NULL;

    if (!server || !player || !response)
        return;
    if (!server->config.map.tiles)
        return;
    if (x < 0 || x >= server->config.width || y < 0
        || y >= server->config.height)
        return;
    if (!server->config.map.tiles[y])
        return;
    tile = &server->config.map.tiles[y][x];
    strcat(response, "player");
    for (int i = 0; i < RESOURCE_TYPE_COUNT; i++) {
        for (int j = 0; j < tile->resources[i]; j++)
            add_single_resource(response, i);
    }
}
