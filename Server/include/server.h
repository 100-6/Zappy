/*
** EPITECH PROJECT, 2025
** Server
** File description:
** server
*/

#ifndef SERVER_H_
    #define SERVER_H_

    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <poll.h>
    #include <stdbool.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <errno.h>
    #include "map.h"
    #include "resource_spawn.h"

    #define MAX_CLIENTS  100
    #define MAX_TEAMS    10
    #define MAX_NAME_LEN 50
    #define BUFFER_SIZE  1024

typedef struct player_client_s player_client_t;

typedef enum {
    CLIENT_PLAYER,
    CLIENT_GUI
} client_type_t;

typedef enum {
    ORIENTATION_NORTH,
    ORIENTATION_EAST,
    ORIENTATION_SOUTH,
    ORIENTATION_WEST
} orientation_t;

typedef enum {
    START,
    PAUSE,
    RUN,
} game_state_t;

typedef struct client_base_s {
    int fd;
    int id;
    struct pollfd pollfd;
    client_type_t type;
} client_base_t;

typedef struct gui_client_s {
    client_base_t base;
} gui_client_t;

typedef struct egg_s {
    int id;
    int x;
    int y;
    char team_name[MAX_NAME_LEN];
    bool is_available;
    int id_player;
    struct egg_s *next;
} egg_t;

typedef struct pending_connection_s {
    int fd;
    struct pending_connection_s *next;
} pending_connection_t;

typedef struct server_config_s {
    int port;
    int width;
    int height;
    char teams[MAX_TEAMS][MAX_NAME_LEN];
    int nb_teams;
    int clients_nb;
    int freq;
    int tick_duration_ms;
    map_t map;
    egg_t *eggs;
    game_state_t state;
} server_config_t;

typedef struct server_s {
    int socket_fd;
    struct sockaddr_in address;
    int nb_clients;
    client_base_t *clients[MAX_CLIENTS];
    server_config_t config;
    int available_slots[MAX_TEAMS];
    bool game_ended;
    int tick;
    pending_connection_t *pending_connections;
} server_t;

typedef struct queued_action_s {
    char *command;
    char **args;
    int remaining_ticks;
    void (*handler)(server_t *, player_client_t *, char **);
    struct queued_action_s *next;
} queued_action_t;

typedef struct player_client_s {
    client_base_t base;
    int x, y;
    orientation_t orientation;
    int level;
    int life_units;
    int inventory[7];
    char team_name[MAX_NAME_LEN];
    int team_index;
    int is_in_egg;
    queued_action_t *action_queue;
    int ticks_since_last_life_loss;
    int next_food_consumption_tick;
    bool is_alive;
} player_client_t;

typedef struct egg_info_s {
    int id;
    int x;
    int y;
    int id_player;
    char *team_name;
} egg_info_t;

typedef struct player_init_data_s {
    server_t *server;
    int fd;
    int id;
    int team_index;
} player_init_data_t;

int parse_arguments(int argc, char **argv, server_config_t *config);
int init_server(server_t *server);
int run_server(server_t *server);
int handle_new_connection(server_t *server);
int handle_client_message(server_t *server, int index);
void print_usage(void);
void process_pending_connections(server_t *server);
void cleanup_server(server_t *server);
void process_player_actions(server_t *srv);

void handle_gui_command(server_t *server, gui_client_t *client, char **args);

void cmd_msz(server_t *server, gui_client_t *client, char **args);
void cmd_bct(server_t *server, gui_client_t *client, char **args);
void cmd_mct(server_t *server, gui_client_t *client, char **args);
void cmd_tna(server_t *server, gui_client_t *client, char **args);
void cmd_ppo(server_t *server, gui_client_t *client, char **args);
void cmd_plv(server_t *server, gui_client_t *client, char **args);
void cmd_pin(server_t *server, gui_client_t *client, char **args);
void cmd_sgt(server_t *server, gui_client_t *client, char **args);
void cmd_sst(server_t *server, gui_client_t *client, char **args);

void handle_player_command(server_t *server, player_client_t *player,
    char **args);

void cmd_forward(server_t *server, player_client_t *player, char **args);
void cmd_right(server_t *server, player_client_t *player, char **args);
void cmd_left(server_t *server, player_client_t *player, char **args);
void cmd_inventory(server_t *server, player_client_t *player, char **args);
void cmd_connect_nbr(server_t *server, player_client_t *player, char **args);
void cmd_broadcast(server_t *server, player_client_t *player, char **args);
void cmd_eject(server_t *server, player_client_t *player, char **args);
void cmd_take(server_t *server, player_client_t *player, char **args);
void cmd_set(server_t *server, player_client_t *player, char **args);
void cmd_look(server_t *server, player_client_t *player, char **args);
void cmd_fork(server_t *server, player_client_t *player, char **args);
void cmd_incantation(server_t *server, player_client_t *player, char **args);
void cmd_unknow(server_t *server, player_client_t *player, char **args);

void process_player_life_consumption(server_t *server);
bool player_can_act(player_client_t *player);

egg_t *add_list_egg(egg_t *head, egg_info_t info);
void free_eggs(egg_t **egg, server_t *server);
void pop_unavailable_eggs(egg_t **egg_list, server_t *server);

bool check_game_end(server_t *server);
void send_game_end(server_t *server);

int get_next_egg_id(void);
void clear_player_action_queue(player_client_t *player);

#endif /* !SERVER_H_ */
