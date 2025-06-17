/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** direction
*/

#ifndef DIRECTION_H_
    #define DIRECTION_H_

    #include "player_cmd.h"

int calculate_direction(player_client_t *receiver, player_client_t *sender,
    server_t *server);
int adjust_direction_for_orientation(int direction, orientation_t orientation);
int get_opposite_direction(orientation_t direction);
void move_player_in_direction(player_client_t *player,
    orientation_t direction, server_t *server);
void get_coordinates_at_distance_offset(server_t *server,
    int *x, int *y, int distance);
void move_one_step(int *x, int *y, orientation_t orientation,
    server_t *server);

#endif /* !DIRECTION_H_ */
