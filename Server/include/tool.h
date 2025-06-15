/*
** EPITECH PROJECT, 2025
** Server
** File description:
** tool
*/

#ifndef TOOL_H_
    #define TOOL_H_

    #define DELETE_ALL_SPACE 0
    #define LEAVE_SPACE 1

    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <stdio.h>

char **my_str_to_word_array(char *str, char const separator,
    int handling_space);
void free_double_char(char **str);
char *my_strdup(char const *src);

#endif /* !TOOL_H_ */
