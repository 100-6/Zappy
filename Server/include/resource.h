/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** resource
*/

#ifndef RESOURCE_H_
    #define RESOURCE_H_

    #include "player_cmd.h"
    #include "gui_protocol.h"


int get_resource_id(const char *resource_name);
bool take_resource_from_tile(server_t *server, player_client_t *player,
    int resource_id);
bool set_resource_on_tile(server_t *server, player_client_t *player,
    int resource_id);

#endif /* !RESOURCE_H_ */
