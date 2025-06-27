/*
** EPITECH PROJECT, 2023
** my_strcmp
** File description:
** my_strcmp
*/
#include "tool.h"

static int strlen_without_tab(char *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\0')
            count++;
    }
    return count;
}

static char *delete_tab(char *str)
{
    int len = strlen_without_tab(str);
    char *good_str = malloc(sizeof(char) * (len + 1));
    int k = 0;

    if (!good_str) {
        free(str);
        return NULL;
    }
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t') {
            good_str[k] = str[i];
            k++;
        }
    }
    good_str[len] = '\0';
    free(str);
    return good_str;
}

static int nbr_str_no_void(char **str)
{
    int count = 0;

    for (int i = 0; str[i] != NULL; i++) {
        if (strlen(str[i]) > 0)
            count++;
    }
    return count;
}

static char **delete_useless_str(char **str)
{
    int len = nbr_str_no_void(str);
    char **good_str = malloc(sizeof(char *) * (len + 1));
    int k = 0;

    if (!good_str)
        return NULL;
    for (int i = 0; str[i] != NULL; i++) {
        if (strlen(str[i]) > 0) {
            good_str[k] = my_strdup(str[i]);
            if (!good_str[k]) {
                for (int j = 0; j < k; j++)
                    free(good_str[j]);
                free(good_str);
                return NULL;
            }
            k++;
        }
    }
    good_str[len] = NULL;
    return good_str;
}

int measure_str(const char *str, char const separator)
{
    int count = 0;
    int len = strlen(str);

    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == separator)
            count++;
    if (str[len - 1] != separator)
        count++;
    return count;
}

char **my_str_to_word_array_2(char const *str, char const separator)
{
    int nbr_str = measure_str(str, separator);
    char **good_str = malloc(sizeof(char *) * (nbr_str + 1));
    int len = 0;
    int j = 0;
    int k = 0;

    if (!good_str)
        return NULL;
    for (int i = 0; i < nbr_str; i++) {
        for (j = k; str[j] != separator && str[j] != '\0'; j++)
            len++;
        good_str[i] = malloc(sizeof(char) * (len + 1));
        if (!good_str[i]) {
            for (int l = 0; l < i; l++)
                free(good_str[l]);
            free(good_str);
            return NULL;
        }
        for (j = 0; j < len; j++) {
            good_str[i][j] = str[k];
            k++;
        }
        good_str[i][j] = '\0';
        k++;
        len = 0;
    }
    good_str[nbr_str] = NULL;
    return good_str;
}

int no_word(char const *str)
{
    int out = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ') {
            out = 1;
            break;
        }
    }
    return out;
}

void replace_tabs_with_space(char *str)
{
    char *src = str;

    if (str == NULL)
        return;
    while (*src) {
        if (*src == '\t')
            *src = ' ';
        src++;
    }
}

char **my_str_to_word_array(char *str, char const separator,
    int handling_space)
{
    char **str2 = NULL;
    char **good_str = NULL;

    replace_tabs_with_space(str);
    if (str == NULL || strlen(str) == 0 || no_word(str) == 0)
        return NULL;
    str2 = my_str_to_word_array_2(str, separator);
    if (!str2)
        return NULL;
    if (handling_space == LEAVE_SPACE) {
        return str2;
    } else {
        for (int i = 0; str2[i] != NULL; i++) {
            str2[i] = delete_tab(str2[i]);
            if (!str2[i]) {
                for (int j = 0; j < i; j++)
                    free(str2[j]);
                free(str2);
                return NULL;
            }
        }
        good_str = delete_useless_str(str2);
        free_double_char(str2);
    }
    return good_str;
}
