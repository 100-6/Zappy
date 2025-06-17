/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** look_utils
*/

#include "player_cmd.h"
#include "look_utils.h"
#include "direction.h"

static orientation_t get_perpendicular_direction(orientation_t orientation,
    bool right)
{
    if (right)
        return (orientation + 1) % 4;
    else
        return (orientation - 1 + 4) % 4;
}

static void add_single_resource(char *response, int resource_type)
{
    if (strlen(response) > 1)
        strcat(response, " ");
    if (resource_type == FOOD)
        strcat(response, "food");
    if (resource_type == LINEMATE)
        strcat(response, "linemate");
    if (resource_type == DERAUMERE)
        strcat(response, "deraumere");
    if (resource_type == SIBUR)
        strcat(response, "sibur");
    if (resource_type == MENDIANE)
        strcat(response, "mendiane");
    if (resource_type == PHIRAS)
        strcat(response, "phiras");
    if (resource_type == THYSTAME)
        strcat(response, "thystame");
}

static void add_players_to_response(char *response, server_t *server,
    int x, int y)
{
    player_client_t *player;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i])
            continue;
        if (server->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *)server->clients[i];
        if (player->x != x || player->y != y)
            continue;
        if (strlen(response) > 1)
            strcat(response, " ");
        strcat(response, "player");
    }
}

static void add_resources_to_response(char *response, tile_t *tile)
{
    for (int r = 0; r < RESOURCE_TYPE_COUNT; r++) {
        for (int count = 0; count < tile->resources[r]; count++)
            add_single_resource(response, r);
    }
}

static void add_tile_content(char *response, tile_t *tile, server_t *server,
    int position)
{
    int x = position % server->config.width;
    int y = position / server->config.width;

    add_players_to_response(response, server, x, y);
    add_resources_to_response(response, tile);
}

static void calculate_offset_position(int *tile_x, int *tile_y,
    orientation_t orientation, server_t *server)
{
    move_one_step(tile_x, tile_y, orientation, server);
}

static void add_separator_if_needed(char *response, int distance,
    int offset, player_client_t *player)
{
    int range = (distance == 0) ? 0 : distance;

    if (distance < player->level || offset < range)
        strcat(response, ",");
}

static void process_offset_movement(int *tile_x, int *tile_y,
    player_client_t *player, server_t *server)
{
    orientation_t perp_dir;

    perp_dir = get_perpendicular_direction(player->orientation, true);
    calculate_offset_position(tile_x, tile_y, perp_dir, server);
}

static void handle_tile_with_offset(server_t *server, player_client_t *player,
    char *response, int distance)
{
    int tile_x = player->x;
    int tile_y = player->y;
    int position;

    get_coordinates_at_distance_offset(server, &tile_x, &tile_y, distance);
    process_offset_movement(&tile_x, &tile_y, player, server);
    position = tile_y * server->config.width + tile_x;
    add_tile_content(response, &server->config.map.tiles[tile_y][tile_x],
        server, position);
}

void process_distance_range(server_t *server, player_client_t *player,
    char *response, int distance)
{
    int range = (distance == 0) ? 0 : distance;

    for (int offset = -range; offset <= range; offset++) {
        if (distance > 0 || offset == 0)
            handle_tile_with_offset(server, player, response, distance);
        add_separator_if_needed(response, distance, offset, player);
    }
}
