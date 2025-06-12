/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** server
*/

#ifndef SERVER_H_
#define SERVER_H_

#define MAX_CLIENTS 100
#define MAX_TEAMS 10
#define MAX_NAME_LEN 50
#define BUFFER_SIZE 1024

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

typedef struct server_config_s{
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
    struct pollfd pollfds;
    int nb_clients;
    server_config_t config;
} server_t;

typedef struct client_s {
    struct pollfd pollfds;
} client_t;

typedef struct client_session_s {
    server_t *server;
    client_t *client;
} client_session_t;

int parse_arguments(int argc, char **argv, server_config_t *config);
int init_server(server_t *server);
int run_server(server_t *server, client_t *client);
void print_usage(void);

#endif /* !SERVER_H_ */