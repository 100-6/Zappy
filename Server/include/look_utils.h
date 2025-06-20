/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** look_utils
*/

#ifndef LOOK_UTILS_H_
    #define LOOK_UTILS_H_

    #include "server.h"

typedef struct look_data_s {
    server_t *server;
    player_client_t *player;
    char *response;
    int distance;
} look_data_t;

typedef struct position_s {
    int x;
    int y;
} position_t;

void add_current_tile_content(server_t *server,
    player_client_t *player, char *response);
void process_distance_range(look_data_t *data);
#endif /* !LOOK_UTILS_H_ */
