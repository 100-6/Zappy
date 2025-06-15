/*
** EPITECH PROJECT, 2025
** Server
** File description:
** main
*/

#include "server.h"
#include <getopt.h>

void print_usage(void)
{
    printf("USAGE: ./zappy_server -p port -x width -y height -n");
    printf(" name1 name2 ... -c clientsNb -f freq\n");
    printf("    -p port         port number\n");
    printf("    -x width        width of the world\n");
    printf("    -y height       height of the world\n");
    printf("    -n name1 name2  name of the team\n");
    printf("    -c clientsNb    number of authorized clients per team\n");
    printf("    -f freq         reciprocal of time");
    printf(" unit for execution of actions\n");
}

int main(int argc, char **argv)
{
    server_t server = {0};
    int result = parse_arguments(argc, argv, &server.config);

    if (result <= 0)
        return (result == 0) ? 0 : 84;
    if (init_server(&server) == -1) {
        fprintf(stderr, "Error: Failed to initialize server\n");
        return 84;
    }
    printf("Server started on port %d\n", server.config.port);
    printf("World size: %dx%d\n", server.config.width, server.config.height);
    printf("Teams: ");
    for (int i = 0; i < server.config.nb_teams; i++)
        printf("%s ", server.config.teams[i]);
    printf("\n");
    if (run_server(&server) == -1) {
        fprintf(stderr, "Error: Server failed\n");
        return 84;
    }
    return 0;
}
