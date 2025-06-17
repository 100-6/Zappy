/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** direction
*/

#ifndef DIRECTION_H_
    #define DIRECTION_H_

    #include "player_cmd.h"

void calculate_shortest_distance(int *dx, int *dy, int width, int height);
int get_direction_from_delta(int dx, int dy);
int calculate_direction(player_client_t *receiver, player_client_t *sender,
    server_t *server);
int adjust_direction_for_orientation(int direction, orientation_t orientation);

#endif /* !DIRECTION_H_ */
