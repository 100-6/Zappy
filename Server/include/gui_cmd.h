/*
** EPITECH PROJECT, 2025
** Server
** File description:
** gui_cmdd
*/

#ifndef GUI_CMD_H_
    #define GUI_CMD_H_

    #include "server.h"

    #define GUI_CMD_MSZ     "msz"
    #define GUI_CMD_BCT     "bct"
    #define GUI_CMD_MCT     "mct"
    #define GUI_CMD_TNA     "tna"
    #define GUI_CMD_PPO     "ppo"
    #define GUI_CMD_PLV     "plv"
    #define GUI_CMD_PIN     "pin"
    #define GUI_CMD_SGT     "sgt"
    #define GUI_CMD_SST     "sst"
    #define GUI_CMD_UNKNOW  "suc\n"

void cmd_msz(server_t *server, gui_client_t *client, char **args);
void cmd_bct(server_t *server, gui_client_t *client, char **args);
void cmd_mct(server_t *server, gui_client_t *client, char **args);
void cmd_tna(server_t *server, gui_client_t *client, char **args);
void cmd_ppo(server_t *server, gui_client_t *client, char **args);
void cmd_plv(server_t *server, gui_client_t *client, char **args);
void cmd_pin(server_t *server, gui_client_t *client, char **args);
void cmd_sgt(server_t *server, gui_client_t *client, char **args);
void cmd_sst(server_t *server, gui_client_t *client, char **args);

typedef struct gui_command_s {
    const char *cmd;
    void (*handler)(server_t *, gui_client_t *, char **);
} gui_command_t;

static const gui_command_t gui_commands[] = {
    { GUI_CMD_MSZ, cmd_msz },
    { NULL, NULL },
};

    // { GUI_CMD_MSZ, cmd_msz },
    // { GUI_CMD_BCT, cmd_bct },
    // { GUI_CMD_MCT, cmd_mct },
    // { GUI_CMD_TNA, cmd_tna },
    // { GUI_CMD_PPO, cmd_ppo },
    // { GUI_CMD_PLV, cmd_plv },
    // { GUI_CMD_PIN, cmd_pin },
    // { GUI_CMD_SGT, cmd_sgt },
    // { GUI_CMD_SST, cmd_sst },

#endif /* !GUI_CMDD_H_ */
