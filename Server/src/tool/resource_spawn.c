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

    return (int)(map_size * density);
}

static void spawn_single_resource(server_t *server, int resource_type, int qty)
{
    int x;
    int y;
    tile_t *tile;

    for (int i = 0; i < qty; i++) {
        x = get_random(server->config.width - 1);
        y = get_random(server->config.height - 1);
        tile = &server->config.map.tiles[y][x];
        tile->resources[resource_type]++;
        send_tile_update_to_gui(server, x, y);
    }
}

void spawn_resources(server_t *server)
{
    int quantity;

    for (int resource = 0; resource < RESOURCE_TYPE_COUNT; resource++) {
        quantity = calculate_resource_quantity(server, resource);
        spawn_single_resource(server, resource, quantity);
    }
    printf("Resources spawned at tick %d\n", server->tick);
}
