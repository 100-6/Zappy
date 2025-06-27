/*
** EPITECH PROJECT, 2023
** my_str_to_word_array
** File description:
** Main string to word array conversion functions
*/
#include "tool.h"

static void count_separator(char c, char separator, int *count)
{
    if (c == separator)
        (*count)++;
}

int measure_str(const char *str, char const separator)
{
    int count = 0;
    int len = strlen(str);

    for (int i = 0; str[i] != '\0'; i++)
        count_separator(str[i], separator, &count);
    if (str[len - 1] != separator)
        count++;
    return count;
}

static void calculate_word_length(const char *str,
    int *j, int k,
    char separator, int *len)
{
    for (*j = k; str[*j] != separator
        && str[*j] != '\0'; (*j)++)
        (*len)++;
}

static void copy_word_chars(const char *str,
    char **good_str, int i,
    int len, int *k)
{
    for (int j = 0; j < len; j++) {
        good_str[i][j] = str[*k];
        (*k)++;
    }
}

static bool allocate_and_copy_word(const char *str, char **good_str,
    int i, int *k, int len)
{
    int j;

    good_str[i] = malloc(sizeof(char) * (len + 1));
    if (!good_str[i]) {
        for (int l = 0; l < i; l++)
            free(good_str[l]);
        free(good_str);
        return false;
    }
    copy_word_chars(str, good_str, i, len, k);
    good_str[i][len] = '\0';
    (*k)++;
    return true;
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
        calculate_word_length(str, &j, k, separator, &len);
        if (!allocate_and_copy_word(str, good_str, i, &k, len))
            return NULL;
        len = 0;
    }
    good_str[nbr_str] = NULL;
    return good_str;
}

static bool cleanup_str2_on_failure(char **str2, int i)
{
    for (int j = 0; j < i; j++)
        free(str2[j]);
    free(str2);
    return false;
}

static bool process_str2_element(char **str2, int i)
{
    str2[i] = delete_tab(str2[i]);
    if (!str2[i])
        return cleanup_str2_on_failure(str2, i);
    return true;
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
    if (handling_space == LEAVE_SPACE)
        return str2;
    for (int i = 0; str2[i] != NULL; i++) {
        if (!process_str2_element(str2, i))
            return NULL;
    }
    good_str = delete_useless_str(str2);
    free_double_char(str2);
    return good_str;
}
