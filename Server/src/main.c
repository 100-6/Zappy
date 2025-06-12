/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** main
*/

#include "server.h"
#include <getopt.h>

void print_usage(void)
{
    printf("USAGE: ./zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq\n");
    printf("    -p port         port number\n");
    printf("    -x width        width of the world\n");
    printf("    -y height       height of the world\n");
    printf("    -n name1 name2  name of the team\n");
    printf("    -c clientsNb    number of authorized clients per team\n");
    printf("    -f freq         reciprocal of time unit for execution of actions\n");
}

int parse_teams_arguments(int argc, char **argv, server_config_t *config)
{
    while (optind < argc && argv[optind][0] != '-' && config->nb_teams < MAX_TEAMS) {
        strncpy(config->teams[config->nb_teams], argv[optind], MAX_NAME_LEN - 1);
        config->teams[config->nb_teams][MAX_NAME_LEN - 1] = '\0';
        config->nb_teams++;
        optind++;
    }
    return 0;
}

int parse_arguments(int argc, char **argv, server_config_t *config)
{
    int opt;
    
    if (argc < 2) {
        print_usage();
        return -1;
    }
    
    if (strcmp(argv[1], "help") == 0) {
        print_usage();
        return 0;
    }
    
    config->port = -1;
    config->width = -1;
    config->height = -1;
    config->nb_teams = 0;
    config->clients_nb = -1;
    config->freq = 100;
    
    while ((opt = getopt(argc, argv, "p:x:y:n:c:f:")) != -1) {
        switch (opt) {
            case 'p':
                config->port = atoi(optarg);
                break;
            case 'x':
                config->width = atoi(optarg);
                break;
            case 'y':
                config->height = atoi(optarg);
                break;
            case 'n':
                optind--;
                parse_teams_arguments(argc, argv, config);
                break;
            case 'c':
                config->clients_nb = atoi(optarg);
                break;
            case 'f':
                config->freq = atoi(optarg);
                break;
            default:
                print_usage();
                return -1;
        }
    }
    
    if (config->port <= 0 || config->width <= 0 || config->height <= 0 || 
        config->nb_teams == 0 || config->clients_nb <= 0) {
        fprintf(stderr, "Error: Missing or invalid required arguments\n");
        print_usage();
        return -1;
    }
    
    return 1;
}

int main(int argc, char **argv)
{
    client_session_t session;
    int result;

    session.server = malloc(sizeof(server_t));
    session.client = malloc(sizeof(client_t) * (MAX_CLIENTS + 1));

    result = parse_arguments(argc, argv, &session.server->config);
    if (result <= 0)
        return (result == 0) ? 0 : 84;
    
    if (init_server(session.server) == -1) {
        fprintf(stderr, "Error: Failed to initialize server\n");
        return 84;
    }

    printf("Server started on port %d\n", session.server->config.port);
    printf("World size: %dx%d\n", session.server->config.width, session.server->config.height);
    printf("Teams: ");
    for (int i = 0; i < session.server->config.nb_teams; i++)
        printf("%s ", session.server->config.teams[i]);
    printf("\n");

    if (run_server(session.server, session.client) == -1) {
        fprintf(stderr, "Error: Server failed\n");
        return 84;
    }
    return 0;
}
