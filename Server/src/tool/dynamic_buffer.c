/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** dynamic_buffer
*/

#include "dynamic_buffer.h"
#include <sys/socket.h>

dynamic_buffer_t *create_dynamic_buffer(void)
{
    dynamic_buffer_t *buffer = malloc(sizeof(dynamic_buffer_t));

    if (!buffer)
        return NULL;
    buffer->data = malloc(INITIAL_BUFFER_SIZE);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->data[0] = '\0';
    buffer->size = 0;
    buffer->capacity = INITIAL_BUFFER_SIZE;
    return buffer;
}

void destroy_dynamic_buffer(dynamic_buffer_t *buffer)
{
    if (!buffer)
        return;
    if (buffer->data)
        free(buffer->data);
    free(buffer);
}

int expand_buffer_if_needed(dynamic_buffer_t *buffer, size_t needed_size)
{
    size_t new_capacity = buffer->capacity;
    char *new_data = NULL;

    if (!buffer || needed_size <= buffer->capacity)
        return 0;
    if (needed_size > MAX_BUFFER_SIZE)
        return -1;
    while (new_capacity < needed_size)
        new_capacity *= GROWTH_FACTOR;
    if (new_capacity > MAX_BUFFER_SIZE)
        new_capacity = MAX_BUFFER_SIZE;
    new_data = realloc(buffer->data, new_capacity);
    if (!new_data)
        return -1;
    buffer->data = new_data;
    buffer->capacity = new_capacity;
    return 0;
}

static int receive_data_chunk(int fd, dynamic_buffer_t *buffer)
{
    char temp_buffer[512];
    int bytes = recv(fd, temp_buffer, sizeof(temp_buffer) - 1, 0);
    size_t needed_size;

    if (bytes <= 0)
        return bytes;
    needed_size = buffer->size + bytes + 1;
    if (expand_buffer_if_needed(buffer, needed_size) == -1)
        return -1;
    memcpy(buffer->data + buffer->size, temp_buffer, bytes);
    buffer->size += bytes;
    buffer->data[buffer->size] = '\0';
    return bytes;
}

int read_from_socket(int fd, dynamic_buffer_t *buffer)
{
    int total_bytes = 0;
    int bytes;

    reset_buffer(buffer);
    while (1) {
        bytes = receive_data_chunk(fd, buffer);
        if (bytes <= 0)
            break;
        total_bytes += bytes;
        if (bytes < 512)
            break;
    }
    return total_bytes;
}

void reset_buffer(dynamic_buffer_t *buffer)
{
    if (!buffer)
        return;
    buffer->size = 0;
    if (buffer->data)
        buffer->data[0] = '\0';
}
