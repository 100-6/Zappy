/*
** EPITECH PROJECT, 2025
** Server
** File description:
** fork_command
*/

#include "player_cmd.h"
#include "gui_protocol.h"
#include "tool.h"

int get_next_egg_id(void)
{
    static int next_id = -1;

    next_id++;
    return next_id;
}

void cmd_fork(server_t *server, player_client_t *player, char **args)
{
    egg_info_t info;
    egg_t *new_egg = NULL;

    (void)args;
    info.id = get_next_egg_id();
    info.team_name = my_strdup(player->team_name);
    info.x = player->x;
    info.y = player->y;
    info.id_player = player->base.id;
    server->config.eggs = add_list_egg(server->config.eggs, info);
    server->available_slots[player->team_index]++;
    new_egg = server->config.eggs;
    while (new_egg && new_egg->id != info.id)
        new_egg = new_egg->next;
    if (new_egg)
        send_eggs_laid(server, new_egg);
    send_gui_player_fork(server, player);
    send(player->base.fd, "ok\n", 3, 0);
    free(info.team_name);
    printf("An egg is laided\n");
}
