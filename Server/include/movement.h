/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** movement
*/

#ifndef MOVEMENT_H_
    #define MOVEMENT_H_

    #include "server.h"

void move_one_step(int *x, int *y, orientation_t orientation,
    server_t *server);
void get_coordinates_at_distance_offset(server_t *server,
    int *x, int *y, int distance);
void move_player_in_direction(player_client_t *player,
    orientation_t direction, server_t *server);
int get_opposite_direction(orientation_t direction);

#endif /* !MOVEMENT_H_ */
