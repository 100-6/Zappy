/*
** EPITECH PROJECT, 2025
** Server
** File description:
** response_utils
*/

#include "tool.h"
#include "response_manager.h"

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
