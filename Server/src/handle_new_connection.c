/*
** EPITECH PROJECT, 2025
** Server
** File description:
** handle_new_connection
*/

#include "server.h"
#include "gui_protocol.h"
#include "tool.h"

static int accept_connection(server_t *server, int *new_fd)
{
    struct sockaddr_in cli_addr;
    socklen_t len = sizeof(cli_addr);

    *new_fd = accept(server->socket_fd, (struct sockaddr *)&cli_addr, &len);
    if (*new_fd == -1) {
        perror("accept");
        return -1;
    }
    if (server->nb_clients >= MAX_CLIENTS) {
        close(*new_fd);
        fprintf(stderr, "Max clients atteints. Connexion refusée.\n");
        return -1;
    }
    return 0;
}

static void setup_gui_client(server_t *server, int fd)
{
    gui_client_t *gui = calloc(1, sizeof(gui_client_t));
    egg_t *node = server->config.eggs;

    gui->base.fd = fd;
    gui->base.pollfd.fd = fd;
    gui->base.pollfd.events = POLLIN;
    gui->base.pollfd.revents = 0;
    gui->base.type = CLIENT_GUI;
    server->clients[server->nb_clients] = (client_base_t *)gui;
    server->nb_clients++;
    send_map_size_start(server);
    send_frequency_start(server);
    send_all_ressource_tile_start(server);
    send_all_team_start(server);
    while (node) {
        send_eggs_laid_start(server, node);
        node = node->next;
    }
    printf("Client GUI connecté.\n");
}

static void init_player_base(player_client_t *player, player_init_data_t *init)
{
    player->base.fd = init->fd;
    player->base.id = init->id;
    player->base.pollfd.fd = init->fd;
    player->base.pollfd.events = POLLIN;
    player->base.pollfd.revents = 0;
    player->base.type = CLIENT_PLAYER;
    strncpy(player->team_name, init->server->config.teams[init->team_index],
        MAX_NAME_LEN);
    player->team_index = init->team_index;
    player->life_units = 1260;
    player->action_queue = NULL;
    player->level = 1;
    player->is_alive = true;
    player->inventory[FOOD] = 10;
}

static void initialize_player_from_egg(player_client_t *player, egg_t *egg,
    player_init_data_t *init, server_t *server)
{
    init_player_base(player, init);
    player->x = egg->x;
    player->y = egg->y;
    player->is_in_egg = true;
    egg->is_available = false;
    egg->id_player = player->base.id;
    player->ticks_since_last_life_loss = 0;
    player->next_food_consumption_tick = server->tick + 126;
}

static player_client_t *create_player(server_t *server, int fd,
    int team_index, int id)
{
    player_client_t *player = calloc(1, sizeof(player_client_t));
    egg_t *node = server->config.eggs;
    player_init_data_t init = { server, fd, id, team_index };

    if (!player)
        return NULL;
    while (node) {
        if (node->is_available &&
            strcmp(node->team_name, server->config.teams[team_index]) == 0) {
            initialize_player_from_egg(player, node, &init, server);
            break;
        }
        node = node->next;
    }
    return player;
}

static void finalize_player_connection(server_t *server, int fd,
    int team_index, int id)
{
    char response[64];
    player_client_t *player = create_player(server, fd, team_index, id);

    if (!player)
        return;
    server->clients[server->nb_clients] = (client_base_t *)player;
    server->nb_clients++;
    server->available_slots[team_index]--;
    snprintf(response, sizeof(response), "%d\n%d %d\n",
        server->available_slots[team_index], server->config.width,
        server->config.height);
    send(fd, response, strlen(response), 0);
    printf("Client AI connecté dans l'équipe %s.\n", player->team_name);
}

static int find_team_index(server_t *server, const char *team_name)
{
    for (int i = 0; i < server->config.nb_teams; i++) {
        if (strncmp(team_name, server->config.teams[i],
                    strlen(server->config.teams[i])) == 0)
            return i;
    }
    return -1;
}

static bool setup_player_client(server_t *server,
    int fd, const char *team_name)
{
    static int id = 1;
    int team_index = find_team_index(server, team_name);

    if (team_index == -1)
        return false;
    if (server->available_slots[team_index] <= 0)
        return false;
    finalize_player_connection(server, fd, team_index, id++);
    return true;
}

bool verify_if_game_can_start(server_t *server)
{
    for (int i = 0; i < server->config.nb_teams; i++)
        if (server->available_slots[i] != 0)
            return false;
    return true;
}

void start_game(server_t *server)
{
    player_client_t *player;

    server->config.state = RUN;
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i]->type == CLIENT_PLAYER) {
            player = (player_client_t *)server->clients[i];
            player->is_in_egg = false;
        }
    }
    free_eggs(&server->config.eggs, server);
}

int handle_new_connection(server_t *server)
{
    int new_fd;
    char buffer[BUFFER_SIZE] = {0};

    if (accept_connection(server, &new_fd) == -1)
        return -1;
    send(new_fd, "WELCOME\n", 8, 0);
    recv(new_fd, buffer, sizeof(buffer) - 1, 0);
    if (strncmp(buffer, "GRAPHIC", 7) == 0) {
        setup_gui_client(server, new_fd);
    } else {
        if (!setup_player_client(server, new_fd, buffer)) {
            send(new_fd, "ko\n", 3, 0);
            close(new_fd);
        }
    }
    if (verify_if_game_can_start(server) &&
    server->config.state == START)
        start_game(server);
    return 0;
}
