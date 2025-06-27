/*
** EPITECH PROJECT, 2025
** Server
** File description:
** gui_protocol
*/

#ifndef GUI_PROTOCOL_H_
    #define GUI_PROTOCOL_H_

    #include "server.h"

typedef struct incantation_start_s {
    int x;
    int y;
    int level;
    int *players;
    int nb_players;
} incantation_start_t;

typedef struct incantation_end_s {
    int x;
    int y;
    int result;
} incantation_end_t;

void send_to_all_gui(server_t *server, const char *message);
void send_to_last_gui(server_t *server, const char *message);
void send_gui_player_connection(server_t *server, player_client_t *player);
void send_gui_player_position(server_t *server, player_client_t *player);
void send_gui_player_level(server_t *server, player_client_t *player);
void send_gui_player_inventory(server_t *server, player_client_t *player);
void send_gui_player_broadcast(server_t *server, player_client_t *player,
    const char *message);
void send_gui_player_death(server_t *server, int player_id);
void send_gui_resource_drop(server_t *server, player_client_t *player,
    int resource);
void send_gui_resource_take(server_t *server, player_client_t *player,
    int resource);
void send_gui_player_expulsion(server_t *server, player_client_t *player);
void send_gui_incantation_start(server_t *server,
    incantation_start_t *incantation);
void send_gui_incantation_end(server_t *server,
    incantation_end_t *incantation);
void send_eggs_laid(server_t *server, egg_t *egg);
void send_gui_player_fork(server_t *server, player_client_t *player);
void send_egg_is_death(server_t *server, egg_t *egg);
void send_player_connect_to_egg_event(server_t *server, egg_t *egg);

void send_ressource_tile(server_t *server, player_client_t *player);
void send_eggs_laid_start(server_t *server, egg_t *egg);
void send_map_size_start(server_t *server);
void send_frequency_start(server_t *server);
void send_all_ressource_tile_start(server_t *server);
void send_all_team_start(server_t *server);

#endif /* !GUI_PROTOCOL_H_ */
