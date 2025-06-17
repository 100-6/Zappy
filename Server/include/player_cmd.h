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

    #define DURATION_CMD_FORWARD 7
    #define DURATION_CMD_RIGHT 7
    #define DURATION_CMD_LEFT 7
    #define DURATION_CMD_INVENTORY 1
    #define DURATION_CMD_CONNECT_NBR 0
    #define DURATION_CMD_BROADCAST 7
    #define DURATION_CMD_EJECT 7
    #define DURATION_CMD_FORK 42
    #define DURATION_CMD_TAKE 7
    #define DURATION_CMD_SET 7
    #define DURATION_CMD_LOOK 7
    #define DURATION_CMD_INCANTATION 300

typedef struct player_command_s {
    const char *cmd;
    void (*handler)(server_t *, player_client_t *, char **);
} player_command_t;

typedef struct cmd_duration_s {
    const char *cmd;
    int tick_duration;
} cmd_duration_t;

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

static const cmd_duration_t cmd_duration[] = {
    { PLAYER_CMD_FORWARD, DURATION_CMD_FORWARD},
    { PLAYER_CMD_RIGHT, DURATION_CMD_RIGHT},
    { PLAYER_CMD_LEFT, DURATION_CMD_LEFT},
    { PLAYER_CMD_INVENTORY, DURATION_CMD_INVENTORY},
    { PLAYER_CMD_CONNECT_NBR, DURATION_CMD_CONNECT_NBR},
    { PLAYER_CMD_BROADCAST, DURATION_CMD_BROADCAST},
    { PLAYER_CMD_EJECT, DURATION_CMD_EJECT},
    { PLAYER_CMD_FORK, DURATION_CMD_FORK },
    { PLAYER_CMD_TAKE, DURATION_CMD_TAKE},
    { PLAYER_CMD_SET, DURATION_CMD_SET},
    { PLAYER_CMD_LOOK, DURATION_CMD_LOOK},
    { PLAYER_CMD_INCANTATION, DURATION_CMD_INCANTATION},
    { NULL, -1 },
};

#endif /* !PLAYER_CMD_H_ */
