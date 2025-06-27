/*
** EPITECH PROJECT, 2025
** Server
** File description:
** response_manager
*/

#include "response_manager.h"
#include <stdio.h>

response_buffer_t *create_response_buffer(void)
{
    response_buffer_t *buffer = malloc(sizeof(response_buffer_t));

    if (!buffer)
        return NULL;
    buffer->data = malloc(INITIAL_RESPONSE_SIZE);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->data[0] = '\0';
    buffer->size = 0;
    buffer->capacity = INITIAL_RESPONSE_SIZE;
    return buffer;
}

void destroy_response_buffer(response_buffer_t *buffer)
{
    if (!buffer)
        return;
    if (buffer->data)
        free(buffer->data);
    free(buffer);
}

int expand_response_buffer(response_buffer_t *buffer, size_t needed_size)
{
    size_t new_capacity = buffer->capacity;
    char *new_data = NULL;

    if (!buffer)
        return -1;
    while (new_capacity < needed_size)
        new_capacity *= GROWTH_FACTOR;
    new_data = realloc(buffer->data, new_capacity);
    if (!new_data)
        return -1;
    buffer->data = new_data;
    buffer->capacity = new_capacity;
    return 0;
}

int append_to_response(response_buffer_t *buffer, const char *format, ...)
{
    va_list args;
    int needed_length;
    size_t available_space;

    if (!buffer || !format)
        return -1;
    available_space = buffer->capacity - buffer->size;
    va_start(args, format);
    needed_length = vsnprintf(buffer->data + buffer->size,
        available_space, format, args);
    va_end(args);
    if (needed_length < 0)
        return -1;
    if ((size_t)needed_length >= available_space) {
        if (expand_response_buffer(buffer, buffer->size + needed_length + 1) == -1)
            return -1;
        va_start(args, format);
        needed_length = vsnprintf(buffer->data + buffer->size,
            buffer->capacity - buffer->size, format, args);
        va_end(args);
        if (needed_length < 0)
            return -1;
    }
    buffer->size += needed_length;
    return needed_length;
}

int append_string_to_response(response_buffer_t *buffer, const char *str)
{
    size_t str_len;
    size_t needed_size;

    if (!buffer || !str)
        return -1;
    str_len = strlen(str);
    needed_size = buffer->size + str_len + 1;
    if (needed_size > buffer->capacity) {
        if (expand_response_buffer(buffer, needed_size) == -1)
            return -1;
    }
    strcpy(buffer->data + buffer->size, str);
    buffer->size += str_len;
    return str_len;
}

void reset_response_buffer(response_buffer_t *buffer)
{
    if (!buffer)
        return;
    buffer->data[0] = '\0';
    buffer->size = 0;
}

char *get_response_data(response_buffer_t *buffer)
{
    if (!buffer)
        return NULL;
    return buffer->data;
}

size_t get_response_size(response_buffer_t *buffer)
{
    if (!buffer)
        return 0;
    return buffer->size;
}
