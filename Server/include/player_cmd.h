/*
** EPITECH PROJECT, 2025
** Server
** File description:
** player_cmd
*/

#ifndef PLAYER_CMD_H_
    #define PLAYER_CMD_H_

    #include "server.h"

    #define PLAYER_CMD_FORWARD      "Forward"
    #define PLAYER_CMD_RIGHT        "Right"
    #define PLAYER_CMD_LEFT         "Left"
    #define PLAYER_CMD_LOOK         "Look"
    #define PLAYER_CMD_INVENTORY    "Inventory"
    #define PLAYER_CMD_BROADCAST    "Broadcast"
    #define PLAYER_CMD_CONNECT_NBR  "Connect_nbr"
    #define PLAYER_CMD_FORK         "Fork"
    #define PLAYER_CMD_EJECT        "Eject"
    #define PLAYER_CMD_TAKE         "Take"
    #define PLAYER_CMD_SET          "Set"
    #define PLAYER_CMD_INCANTATION  "Incantation"
    #define PLAYER_CMD_UNKNOW       "suc\n"

typedef struct player_command_s {
    const char *cmd;
    void (*handler)(server_t *, player_client_t *, char **);
} player_command_t;

static const player_command_t player_commands[] = {
    { PLAYER_CMD_FORWARD, cmd_forward },
    { PLAYER_CMD_RIGHT, cmd_right },
    { PLAYER_CMD_LEFT, cmd_left },
    { PLAYER_CMD_INVENTORY, cmd_inventory },
    { PLAYER_CMD_CONNECT_NBR, cmd_connect_nbr },
    { PLAYER_CMD_BROADCAST, cmd_broadcast },
    { PLAYER_CMD_EJECT, cmd_eject },
    //{ PLAYER_CMD_FORK, cmd_fork },
    { PLAYER_CMD_TAKE, cmd_take },
    { PLAYER_CMD_SET, cmd_set },
    { PLAYER_CMD_LOOK, cmd_look },
    //{ PLAYER_CMD_INCANTATION, cmd_incantation },
    // { PLAYER_CMD_UNKNOW, cmd_unknow },
    { NULL, NULL },
};

#endif /* !PLAYER_CMD_H_ */
