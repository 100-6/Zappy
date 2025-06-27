/*
** EPITECH PROJECT, 2025
** Server
** File description:
** response_manager
*/

#ifndef RESPONSE_MANAGER_H_
    #define RESPONSE_MANAGER_H_

    #include <stdlib.h>
    #include <string.h>
    #include <stdarg.h>

    #define INITIAL_RESPONSE_SIZE 256
    #define GROWTH_FACTOR 2

typedef struct response_buffer_s {
    char *data;
    size_t size;
    size_t capacity;
} response_buffer_t;

response_buffer_t *create_response_buffer(void);
void destroy_response_buffer(response_buffer_t *buffer);
int expand_response_buffer(response_buffer_t *buffer, size_t needed_size);
int append_to_response(response_buffer_t *buffer, const char *format, ...);
int append_string_to_response(response_buffer_t *buffer, const char *str);
void reset_response_buffer(response_buffer_t *buffer);
char *get_response_data(response_buffer_t *buffer);
size_t get_response_size(response_buffer_t *buffer);

#endif /* !RESPONSE_MANAGER_H_ */
