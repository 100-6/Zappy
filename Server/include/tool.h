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
    #include <time.h>
    #include <stdbool.h>

char **my_str_to_word_array(char *str, char const separator,
    int handling_space);
void free_double_char(char **str);
char *my_strdup(char const *src);
int get_random(int max);
char **copy_double_char(char **args);

char *delete_tab(char *str);
int nbr_str_no_void(char **str);
void cleanup_good_str(char **good_str, int count);
char **delete_useless_str(char **str);
void replace_tabs_with_space(char *str);
int no_word(char const *str);
int measure_str(const char *str, char const separator);
char **my_str_to_word_array_2(char const *str, char const separator);
int no_word(char const *str);
void replace_tabs_with_space(char *str);

typedef struct {
    int i;
    int *k;
} copy_ctx_t;

typedef struct {
    int *j;
    int k;
    int *len;
} length_ctx_t;

typedef struct word_array_ctx_s {
    char **dest;
    const char *str;
    char separator;
    int *j;
    int *k;
    int *len;
} word_array_ctx_t;

#endif /* !TOOL_H_ */
