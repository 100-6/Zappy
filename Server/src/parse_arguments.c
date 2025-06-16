/*
** EPITECH PROJECT, 2025
** Server
** File description:
** parse_arguments
*/

#include "server.h"
#include <getopt.h>

static int parse_teams_arguments(int argc, char **argv,
    server_config_t *config)
{
    while (optind < argc &&
    argv[optind][0] != '-' &&
    config->nb_teams < MAX_TEAMS) {
        strncpy(config->teams[config->nb_teams],
                argv[optind], MAX_NAME_LEN - 1);
        config->teams[config->nb_teams][MAX_NAME_LEN - 1] = '\0';
        config->nb_teams++;
        optind++;
    }
    return 0;
}

static void init_config_defaults(server_config_t *config)
{
    config->port = -1;
    config->width = -1;
    config->height = -1;
    config->nb_teams = 0;
    config->clients_nb = -1;
    config->freq = 100;
}

static void set_config_value(server_config_t *config, int opt)
{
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
        case 'c':
            config->clients_nb = atoi(optarg);
            break;
        case 'f':
            config->freq = atoi(optarg);
            break;
    }
}

static int handle_option(int opt, int argc, char **argv,
    server_config_t *config)
{
    if (opt == 'n') {
        optind--;
        parse_teams_arguments(argc, argv, config);
    } else if (opt == 'p' || opt == 'x' || opt == 'y' ||
        opt == 'c' || opt == 'f') {
        set_config_value(config, opt);
    } else {
        print_usage();
        return (-1);
    }
    return (0);
}

static bool is_config_valid(const server_config_t *config)
{
    return (config->port > 0 &&
        config->width > 0 &&
        config->height > 0 &&
        config->nb_teams > 0 &&
        config->clients_nb > 0);
}

static int parse_options(int argc, char **argv, server_config_t *config)
{
    int opt = getopt(argc, argv, "p:x:y:n:c:f:");

    while (opt != -1) {
        if (handle_option(opt, argc, argv, config) == -1)
            return -1;
        opt = getopt(argc, argv, "p:x:y:n:c:f:");
    }
    init_map(&config->map, config->width, config->height);
    return 0;
}

int parse_arguments(int argc, char **argv, server_config_t *config)
{
    if (argc < 2) {
        print_usage();
        return -1;
    }
    if (strcmp(argv[1], "-help") == 0) {
        print_usage();
        return 0;
    }
    init_config_defaults(config);
    if (parse_options(argc, argv, config) == -1)
        return -1;
    if (!is_config_valid(config)) {
        fprintf(stderr, "Error: Missing or invalid required arguments\n");
        print_usage();
        return -1;
    }
    return 1;
}
