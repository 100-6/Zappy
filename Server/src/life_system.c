/*
** EPITECH PROJECT, 2025
** Year_End_Project
** File description:
** life_system
*/

#include "server.h"
#include "gui_protocol.h"

static void handle_player_death_by_starvation(server_t *server,
    player_client_t *player, int index)
{
    player->is_alive = false;
    clear_player_action_queue(player);
    send(player->base.fd, "dead\n", 5, 0);
    send_gui_player_death(server, player->base.id);
    close(player->base.fd);
    free(player);
    for (int j = index; j < server->nb_clients - 1; j++)
        server->clients[j] = server->clients[j + 1];
    server->nb_clients--;
}

static void consume_player_food(server_t *server, player_client_t *player,
    int index)
{
    if (player->inventory[FOOD] > 0) {
        player->inventory[FOOD]--;
        printf("Player #%d consumed 1 food (%d remaining)\n",
            player->base.id, player->inventory[FOOD]);
        return;
    }
    printf("Player #%d has no food and dies\n", player->base.id);
    handle_player_death_by_starvation(server, player, index);
}

void process_player_life_consumption(server_t *server)
{
    player_client_t *player = NULL;
    bool player_died = false;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *)server->clients[i];
        if (!player->is_alive ||
            server->tick < player->next_food_consumption_tick)
            continue;
        player_died = (player->inventory[FOOD] <= 0);
        consume_player_food(server, player, i);
        if (player_died) {
            i--;
            continue;
        }
        player->next_food_consumption_tick = server->tick + 126;
    }
}

bool player_can_act(player_client_t *player)
{
    return player->is_alive;
}
