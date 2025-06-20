/*
** EPITECH PROJECT, 2025
** Server
** File description:
** client_management
*/

#ifndef CLIENT_MANAGEMENT_H_
    #define CLIENT_MANAGEMENT_H_

    #include "server.h"

bool setup_player_client(server_t *server, int fd, const char *team_name);
void setup_gui_client(server_t *server, int fd);
bool verify_if_game_can_start(server_t *server);
void start_game(server_t *server);

#endif /* !CLIENT_MANAGEMENT_H_ */
