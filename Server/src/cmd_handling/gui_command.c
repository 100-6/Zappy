/*
** EPITECH PROJECT, 2025
** Server
** File description:
** gui_command
*/

#include "server.h"
#include "gui_cmd.h"

void cmd_msz(server_t *server, gui_client_t *client, char **args)
{
    char msg[128];

    (void)args;
    snprintf(msg, sizeof(msg), "msz %d %d\n",
        server->config.width, server->config.height);
    send(client->base.fd, msg, strlen(msg), 0);
    printf("Map size sent to GUI\n");
}

// void cmd_bct(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_mct(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_tna(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_ppo(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_plv(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_pin(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_sgt(server_config_t config, gui_client_t *client, const char **args) {}
// void cmd_sst(server_config_t config, gui_client_t *client, const char **args) {}

void handle_gui_command(server_t *server, gui_client_t *client, char **args)
{
    for (int i = 0; gui_commands[i].cmd != NULL; i++) {
        if (strcmp(args[0], gui_commands[i].cmd) == 0) {
            gui_commands[i].handler(server, client, args);
            return;
        }
    }
    send(client->base.fd, GUI_CMD_UNKNOW, 4, 0);
}
