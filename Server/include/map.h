/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** map
*/

#ifndef MAP_H_
    #define MAP_H_

    #define RESOURCE_TYPE_COUNT 7
    #define MAX_RESOURCE_AMOUNT 5

typedef enum {
    FOOD,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME
} resource_type_t;

typedef struct tile_s {
    int resources[RESOURCE_TYPE_COUNT];
    int player_count;
} tile_t;

typedef struct map_s {
    int width;
    int height;
    tile_t **tiles;
} map_t;

int init_map(map_t *map, int width, int height);
void destroy_map(map_t *map);

#endif /* MAP_H_ */
