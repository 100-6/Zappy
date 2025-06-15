/*
** EPITECH PROJECT, 2025
** Server
** File description:
** gui_command
*/

#include "gui_cmd.h"

// void cmd_bct(server_t *server, gui_client_t *client, char **args) {}
// void cmd_mct(server_t *server, gui_client_t *client, char **args) {}
// void cmd_plv(server_t *server, gui_client_t *client, char **args) {}
// void cmd_pin(server_t *server, gui_client_t *client, char **args) {}
// void cmd_sgt(server_t *server, gui_client_t *client, char **args) {}
// void cmd_sst(server_t *server, gui_client_t *client, char **args) {}

void handle_gui_command(server_t *server, gui_client_t *client, char **args)
{
    for (int i = 0; gui_commands[i].cmd != NULL; i++) {
        if (strcmp(args[0], gui_commands[i].cmd) == 0) {
            gui_commands[i].handler(server, client, args);
            return;
        }
    }
    dprintf(client->base.fd, GUI_CMD_UNKNOW);
}
