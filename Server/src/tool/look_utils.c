/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** look_utils
*/

#include "player_cmd.h"
#include "direction.h"
#include "look_utils.h"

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

void process_distance_range(look_data_t *d)
{
    int start_x = d->player->x;
    int start_y = d->player->y;
    int x = start_x;
    int y = start_y;
    tile_t *tile = NULL;
    position_t pos;

    if (!d || !d->server || !d->player || !d->response)
        return;
    if (!d->server->config.map.tiles)
        return;
    for (int offset = -d->distance; offset <= d->distance; offset++) {
        x = start_x;
        y = start_y;
        switch (d->player->orientation) {
            case ORIENTATION_NORTH:
                y = (y - d->distance + d->server->config.height) % d->server->config.height;
                x = (x + offset + d->server->config.width) % d->server->config.width;
                break;
            case ORIENTATION_SOUTH:
                y = (y + d->distance) % d->server->config.height;
                x = (x - offset + d->server->config.width) % d->server->config.width;
                break;
            case ORIENTATION_EAST:
                x = (x + d->distance) % d->server->config.width;
                y = (y + offset + d->server->config.height) % d->server->config.height;
                break;
            case ORIENTATION_WEST:
                x = (x - d->distance + d->server->config.width) % d->server->config.width;
                y = (y - offset + d->server->config.height) % d->server->config.height;
                break;
        }
        pos.x = x;
        pos.y = y;
        if (x < 0 || x >= d->server->config.width || y < 0 || y >= d->server->config.height)
            continue;
        if (!d->server->config.map.tiles[y])
            continue;
        strcat(d->response, ",");
        tile = &d->server->config.map.tiles[pos.y][pos.x];
        add_resources_to_response(tile, d->response);
        add_players_to_response(d->server, pos, d->player, d->response);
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
    if (x < 0 || x >= server->config.width || y < 0 || y >= server->config.height)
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
