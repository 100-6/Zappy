/*
** EPITECH PROJECT, 2025
** Server
** File description:
** response_manager
*/

#include "tool.h"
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

static int try_first_format(response_buffer_t *buffer, const char *format,
    va_list args, size_t available_space)
{
    int needed_length;

    needed_length = vsnprintf(buffer->data + buffer->size,
        available_space, format, args);
    if (needed_length < 0)
        return -1;
    return needed_length;
}

static int retry_format_after_expand(response_buffer_t *buffer,
    const char *format, va_list args)
{
    int needed_length;

    needed_length = vsnprintf(buffer->data + buffer->size,
        buffer->capacity - buffer->size, format, args);
    if (needed_length < 0)
        return -1;
    return needed_length;
}

static int try_append(response_buffer_t *buffer,
    const char *format, va_list args)
{
    size_t available_space = buffer->capacity - buffer->size;
    int needed_length = try_first_format(buffer, format,
        args, available_space);

    if (needed_length < 0)
        return -1;
    if ((size_t)needed_length >= available_space) {
        if (expand_response_buffer(buffer,
            buffer->size + needed_length + 1) == -1)
            return -1;
        needed_length = retry_format_after_expand(buffer, format, args);
        if (needed_length < 0)
            return -1;
    }
    buffer->size += needed_length;
    return needed_length;
}

int append_to_response(response_buffer_t *buffer, const char *format, ...)
{
    va_list args;
    int result;

    if (!buffer || !format)
        return -1;
    va_start(args, format);
    result = try_append(buffer, format, args);
    va_end(args);
    return result;
}
