/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** eggs_handling
*/

#include "server.h"
#include "gui_protocol.h"

egg_t *add_list_egg(egg_t *head, egg_info_t info)
{
    egg_t *new_egg = malloc(sizeof(egg_t));
    egg_t *current = head;

    if (!new_egg)
        return head;
    new_egg->id = info.id;
    new_egg->x = info.x;
    new_egg->y = info.y;
    new_egg->is_available = true;
    new_egg->id_player = -1;
    strncpy(new_egg->team_name, info.team_name, MAX_NAME_LEN - 1);
    new_egg->team_name[MAX_NAME_LEN - 1] = '\0';
    new_egg->next = NULL;
    if (!head)
        return new_egg;
    while (current->next)
        current = current->next;
    current->next = new_egg;
    return head;
}

void free_eggs(egg_t **egg, server_t *server)
{
    egg_t *tmp;

    while (*egg != NULL) {
        tmp = *egg;
        *egg = (*egg)->next;
        send_egg_is_death(server, tmp);
        free(tmp);
    }
    *egg = NULL;
}
