/*
** EPITECH PROJECT, 2023
** str_utils
** File description:
** String utility functions
*/
#include "tool.h"

static bool is_tab_or_space(char c)
{
    return (c == ' ' || c == '\t');
}

static void count_valid_char(char c, int *count)
{
    if (!is_tab_or_space(c) && c != '\0')
        (*count)++;
}

static int strlen_without_tab(char *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++)
        count_valid_char(str[i], &count);
    return count;
}

static void copy_valid_char(char c, char *good_str, int *k)
{
    if (!is_tab_or_space(c)) {
        good_str[*k] = c;
        (*k)++;
    }
}

char *delete_tab(char *str)
{
    int len = strlen_without_tab(str);
    char *good_str = malloc(sizeof(char) * (len + 1));
    int k = 0;

    if (!good_str) {
        free(str);
        return NULL;
    }
    for (int i = 0; str[i] != '\0'; i++)
        copy_valid_char(str[i], good_str, &k);
    good_str[len] = '\0';
    free(str);
    return good_str;
}

static void count_non_empty_str(char *str, int *count)
{
    if (strlen(str) > 0)
        (*count)++;
}

int nbr_str_no_void(char **str)
{
    int count = 0;

    for (int i = 0; str[i] != NULL; i++)
        count_non_empty_str(str[i], &count);
    return count;
}

void cleanup_good_str(char **good_str, int count)
{
    for (int j = 0; j < count; j++)
        free(good_str[j]);
    free(good_str);
}

static bool process_non_empty_string(char **str, char **good_str,
    int i, int *k)
{
    if (strlen(str[i]) > 0) {
        good_str[*k] = my_strdup(str[i]);
        if (!good_str[*k]) {
            cleanup_good_str(good_str, *k);
            return false;
        }
        (*k)++;
    }
    return true;
}

char **delete_useless_str(char **str)
{
    int len = nbr_str_no_void(str);
    char **good_str = malloc(sizeof(char *) * (len + 1));
    int k = 0;

    if (!good_str)
        return NULL;
    for (int i = 0; str[i] != NULL; i++) {
        if (!process_non_empty_string(str, good_str, i, &k))
            return NULL;
    }
    good_str[len] = NULL;
    return good_str;
}

static void convert_tab_to_space(char *src)
{
    if (*src == '\t')
        *src = ' ';
}

void replace_tabs_with_space(char *str)
{
    char *src = str;

    if (str == NULL)
        return;
    while (*src) {
        convert_tab_to_space(src);
        src++;
    }
}

static void find_non_space_char(const char *str, int *out)
{
    if (*str != ' ')
        *out = 1;
}

int no_word(char const *str)
{
    int out = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        find_non_space_char(&str[i], &out);
        if (out == 1)
            break;
    }
    return out;
}
