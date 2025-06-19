/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** incantation
*/

#ifndef INCANTATION_H_
    #define INCANTATION_H_

    #include "server.h"

typedef struct elevation_requirements_s {
    int level;
    int nb_players;
    int linemate;
    int deraumere;
    int sibur;
    int mendiane;
    int phiras;
    int thystame;
} elevation_requirements_t;

bool check_elevation_requirements(server_t *server, player_client_t *player);
bool start_incantation(server_t *server, player_client_t *player);
void complete_incantation(server_t *server, player_client_t *player);

static const elevation_requirements_t elevation_table[] = {
    {1, 1, 1, 0, 0, 0, 0, 0},
    {2, 2, 1, 1, 1, 0, 0, 0},
    {3, 2, 2, 0, 1, 0, 2, 0},
    {4, 4, 1, 1, 2, 0, 1, 0},
    {5, 4, 1, 2, 1, 3, 0, 0},
    {6, 6, 1, 2, 3, 0, 1, 0},
    {7, 6, 2, 2, 2, 2, 2, 1},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

#endif
