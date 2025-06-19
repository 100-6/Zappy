/*
** EPITECH PROJECT, 2025
** Year_End_Project
** File description:
** life_system
*/

#include "server.h"
#include "gui_protocol.h"

static void handle_player_death_by_starvation(server_t *server,
    player_client_t *player)
{
    player->is_alive = false;
    send(player->base.fd, "dead\n", 5, 0);
    send_gui_player_death(server, player->base.id);
}

static void consume_player_food(server_t *server, player_client_t *player)
{
    if (player->inventory[FOOD] > 0) {
        player->inventory[FOOD]--;
        printf("Player #%d consumed 1 food (%d remaining)\n",
            player->base.id, player->inventory[FOOD]);
    } else {
        printf("Player #%d has no food and dies\n", player->base.id);
        handle_player_death_by_starvation(server, player);
    }
}

void process_player_life_consumption(server_t *server)
{
    player_client_t *player = NULL;

    for (int i = 0; i < server->nb_clients; i++) {
        if (!server->clients[i] || server->clients[i]->type != CLIENT_PLAYER)
            continue;
        player = (player_client_t *)server->clients[i];
        if (!player->is_alive ||
            server->tick < player->next_food_consumption_tick)
            continue;
        consume_player_food(server, player);
        if (player->is_alive) {
            player->next_food_consumption_tick = server->tick + 126;
        }
    }
}

bool player_can_act(player_client_t *player)
{
    return player->is_alive;
}

static void process_single_player_life(server_t *server,
    player_client_t *player)
{
    if (!player->is_alive)
        return;
    player->ticks_since_last_life_loss++;
    if (player->ticks_since_last_life_loss >= 126) {
        player->life_units--;
        player->ticks_since_last_life_loss = 0;
        printf("Player #%d lost 1 life unit (%d remaining)\n",
            player->base.id, player->life_units);
        if (player->life_units <= 0)
            handle_player_death_by_starvation(server, player);
    }
}
