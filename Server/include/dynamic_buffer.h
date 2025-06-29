/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** dynamic_buffer
*/

#ifndef DYNAMIC_BUFFER_H_
    #define DYNAMIC_BUFFER_H_

    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>

    #define INITIAL_BUFFER_SIZE 256
    #define MAX_BUFFER_SIZE     8192
    #define GROWTH_FACTOR       2

typedef struct dynamic_buffer_s {
    char *data;
    size_t size;
    size_t capacity;
} dynamic_buffer_t;

dynamic_buffer_t *create_dynamic_buffer(void);
void destroy_dynamic_buffer(dynamic_buffer_t *buffer);
int expand_buffer_if_needed(dynamic_buffer_t *buffer, size_t needed_size);
int read_from_socket(int fd, dynamic_buffer_t *buffer);
void reset_buffer(dynamic_buffer_t *buffer);

#endif
