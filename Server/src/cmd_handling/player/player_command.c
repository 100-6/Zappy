/*
** EPITECH PROJECT, 2025
** Server
** File description:
** player_command
*/

#include "player_cmd.h"
#include "tool.h"

int get_tick_duration(const char *cmd)
{
    for (int i = 0; cmd_duration[i].cmd != NULL; i++) {
        if (strcmp(cmd_duration[i].cmd, cmd) == 0) {
            return cmd_duration->tick_duration;
        }
    }
    return 0;
}

static void add_in_queue_player_action(player_client_t *player,
    char **args, int i)
{
    queued_action_t *action = NULL;
    queued_action_t *tmp = NULL;

    action = calloc(1, sizeof(queued_action_t));
    action->command = strdup(args[0]);
    action->args = args;
    action->handler = player_commands[i].handler;
    action->remaining_ticks = get_tick_duration(args[0]);
    action->next = NULL;
    if (!player->action_queue)
        player->action_queue = action;
    else {
        tmp = player->action_queue;
        while (tmp->next)
            tmp = tmp->next;
        tmp->next = action;
    }
}

void handle_player_command(server_t *srv,
    player_client_t *player, char **args)
{
    (void)srv;
    if (!player_can_act(player)) {
        send(player->base.fd, "dead\n", 5, 0);
        return;
    }
    for (int i = 0; player_commands[i].cmd != NULL; i++) {
        if (strcmp(player_commands[i].cmd, args[0]) == 0 &&
            player->is_in_egg == false) {
            add_in_queue_player_action(player, args, i);
            return;
        }
        if (player->is_in_egg == true) {
            send(player->base.fd, "ko\n", 3, 0);
            return;
        }
    }
    free_double_char(args);
    send(player->base.fd, "suc\n", 4, 0);
}
