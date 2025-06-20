/*
** EPITECH PROJECT, 2025
** Server
** File description:
** take_command
*/

#include "player_cmd.h"
#include "gui_protocol.h"
#include "resource.h"

static void handle_food_consumption(server_t *server, player_client_t *player)
{
    if (player->life_units < 10) {
        player->inventory[FOOD]--;
        player->life_units++;
        player->ticks_since_last_life_loss = 0;
        printf("Player #%d ate food, life restored to %d\n",
            player->base.id, player->life_units);
        send_gui_player_inventory(server, player);
    }
}

void cmd_take(server_t *server, player_client_t *player, char **args)
{
    int resource_id;

    if (!args[1]) {
        send(player->base.fd, "ko\n", 3, 0);
        return;
    }
    resource_id = get_resource_id(args[1]);
    if (resource_id == -1) {
        send(player->base.fd, "ko\n", 3, 0);
        return;
    }
    if (take_resource_from_tile(server, player, resource_id)) {
        if (resource_id == FOOD)
            handle_food_consumption(server, player);
        send_gui_resource_take(server, player, resource_id);
        send(player->base.fd, "ok\n", 3, 0);
    } else {
        send(player->base.fd, "ko\n", 3, 0);
    }
}
