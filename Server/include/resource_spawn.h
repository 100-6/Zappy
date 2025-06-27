/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** resource_spawn
*/

#ifndef RESOURCE_SPAWN_H_
    #define RESOURCE_SPAWN_H_

    #include "map.h"
    #include <stdbool.h>

    #define SPAWN_INTERVAL 20

typedef struct server_s server_t;

void spawn_resources(server_t *server);
void spawn_initial_resources(server_t *server);

#endif /* !RESOURCE_SPAWN_H_ */
