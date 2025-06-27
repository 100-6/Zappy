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
            return cmd_duration[i].tick_duration;
        }
    }
    return 0;
}

static void cleanup_action(queued_action_t *action)
{
    if (!action)
        return;
    if (action->command)
        free(action->command);
    if (action->args)
        free_double_char(action->args);
    free(action);
}

static void add_in_queue_player_action(player_client_t *player,
    char **args, int i)
{
    queued_action_t *action = calloc(1, sizeof(queued_action_t));
    queued_action_t *tmp = NULL;

    if (!action)
        return;
    action->command = strdup(args[0]);
    if (!action->command) {
        free(action);
        return;
    }
    action->args = copy_double_char(args);
    if (!action->args) {
        cleanup_action(action);
        return;
    }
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
        free_double_char(args);
        return;
    }
    for (int i = 0; player_commands[i].cmd != NULL; i++) {
        if (strcmp(player_commands[i].cmd, args[0]) == 0) {
            add_in_queue_player_action(player, args, i);
            free_double_char(args);
            return;
        }
    }
    free_double_char(args);
    send(player->base.fd, "suc\n", 4, 0);
}
