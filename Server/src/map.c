/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** map
*/

#include "map.h"
#include "tool.h"
#include <stdlib.h>
#include <stdio.h>

int init_map_row(map_t *map, int y, int width)
{
    map->tiles[y] = calloc(width, sizeof(tile_t));
    if (!map->tiles[y])
        return -1;
    for (int x = 0; x < width; x++) {
        for (int r = 0; r < RESOURCE_TYPE_COUNT; r++)
            map->tiles[y][x].resources[r] = 0;
        map->tiles[y][x].player_count = 0;
    }
    return 0;
}

static void cleanup_partial_map(map_t *map, int allocated_rows)
{
    for (int j = 0; j < allocated_rows; j++)
        free(map->tiles[j]);
    free(map->tiles);
}

int init_map(map_t *map, int width, int height)
{
    if (!map || width <= 0 || height <= 0)
        return -1;
    map->width = width;
    map->height = height;
    map->tiles = calloc(height, sizeof(tile_t *));
    if (!map->tiles)
        return -1;
    for (int y = 0; y < height; y++) {
        if (init_map_row(map, y, width) == -1) {
            cleanup_partial_map(map, y);
            return -1;
        }
    }
    return 0;
}

void destroy_map(map_t *map)
{
    if (!map || !map->tiles)
        return;
    for (int y = 0; y < map->height; y++) {
        if (map->tiles[y])
            free(map->tiles[y]);
    }
    free(map->tiles);
    map->tiles = NULL;
}
