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

    #define MAX_CLIENTS  100
    #define MAX_TEAMS    10
    #define MAX_NAME_LEN 50
    #define BUFFER_SIZE  1024

typedef enum {
    CLIENT_PLAYER,
    CLIENT_GUI
} client_type_t;

typedef struct client_base_s {
    int fd;
    int id;
    struct pollfd pollfd;
    client_type_t type;
} client_base_t;

typedef struct player_client_s {
    client_base_t base;
    int x, y;
    int orientation;
    int level;
    int life_units;
    int inventory[7];
    char team_name[MAX_NAME_LEN];
} player_client_t;

typedef struct gui_client_s {
    client_base_t base;
} gui_client_t;

typedef struct server_config_s {
    int port;
    int width;
    int height;
    char teams[MAX_TEAMS][MAX_NAME_LEN];
    int nb_teams;
    int clients_nb;
    int freq;
} server_config_t;

typedef struct server_s {
    int socket_fd;
    struct sockaddr_in address;
    int nb_clients;
    client_base_t *clients[MAX_CLIENTS];
    server_config_t config;
} server_t;

// typedef struct player_command_s {
//     const char *cmd;
//     void (*handler)(player_client_t *client, char **args);
// } player_command_t;

int parse_arguments(int argc, char **argv, server_config_t *config);
int init_server(server_t *server);
int run_server(server_t *server);
int handle_new_connection(server_t *server);
int handle_client_message(server_t *server, int index);
void print_usage(void);

void handle_gui_command(server_t *server, gui_client_t *client, char **args);

#endif /* !SERVER_H_ */
