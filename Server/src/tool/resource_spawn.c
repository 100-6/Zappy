/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** resource_spawn
*/

#include "server.h"
#include "resource_spawn.h"
#include "tool.h"
#include "gui_protocol.h"

static const double resource_density[] = {
    0.5,
    0.3,
    0.15,
    0.1,
    0.1,
    0.08,
    0.05
};

static void send_tile_update_to_gui(server_t *server, int x, int y)
{
    char msg[128];
    tile_t *tile = &server->config.map.tiles[y][x];

    snprintf(msg, sizeof(msg),
        "bct %d %d %d %d %d %d %d %d %d\n",
        x, y,
        tile->resources[FOOD],
        tile->resources[LINEMATE],
        tile->resources[DERAUMERE],
        tile->resources[SIBUR],
        tile->resources[MENDIANE],
        tile->resources[PHIRAS],
        tile->resources[THYSTAME]);
    send_to_all_gui(server, msg);
}

static int calculate_resource_quantity(server_t *server, int resource_type)
{
    int map_size = server->config.width * server->config.height;
    double density = resource_density[resource_type];
    int quantity = (int)(map_size * density);

    return (quantity < 1) ? 1 : quantity;
}

static void spawn_resource_randomly(server_t *server, int resource, int count)
{
    tile_t *tile;
    int x = -1;
    int y = -1;

    for (int i = 0; i < count; i++) {
        x = get_random(server->config.width - 1);
        y = get_random(server->config.height - 1);
        tile = &server->config.map.tiles[y][x];
        tile->resources[resource]++;
        send_tile_update_to_gui(server, x, y);
    }
}

static int count_resource_on_map(server_t *server, int resource)
{
    int total = 0;
    tile_t *tile;

    for (int y = 0; y < server->config.height; y++) {
        for (int x = 0; x < server->config.width; x++) {
            tile = &server->config.map.tiles[y][x];
            total += tile->resources[resource];
        }
    }
    return total;
}

static void spawn_missing_resource(server_t *server, int resource)
{
    int expected_qty = calculate_resource_quantity(server, resource);
    int current_qty = count_resource_on_map(server, resource);
    int to_spawn = expected_qty - current_qty;
    int max_spawn_per_cycle;
    int divisor;
    int calculated_spawn;

    if (to_spawn <= 0)
        return;
    divisor = (resource == FOOD) ? 10 : 20;
    calculated_spawn = expected_qty / divisor;
    max_spawn_per_cycle = (calculated_spawn > 0) ? calculated_spawn : 1;
    if (to_spawn > max_spawn_per_cycle)
        to_spawn = max_spawn_per_cycle;
    spawn_resource_randomly(server, resource, to_spawn);
}

void spawn_resources(server_t *server)
{
    for (int resource = 0; resource < RESOURCE_TYPE_COUNT; resource++)
        spawn_missing_resource(server, resource);
}

void spawn_initial_resources(server_t *server)
{
    int quantity = 0;

    for (int resource = 0; resource < RESOURCE_TYPE_COUNT; resource++) {
        quantity = calculate_resource_quantity(server, resource);
        spawn_resource_randomly(server, resource, quantity);
    }
}
