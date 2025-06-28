/*
** EPITECH PROJECT, 2025
** B-YEP-400-PAR-4-1-zappy-eric.le-roux
** File description:
** my_str_to_word_array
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
    char separator, length_ctx_t ctx)
{
    for (*(ctx.j) = ctx.k; str[*(ctx.j)] !=
    separator && str[*(ctx.j)] != '\0'; (*(ctx.j))++)
        (*(ctx.len))++;
}

static void copy_word_chars(const char *str,
    char **good_str, int len, copy_ctx_t ctx)
{
    for (int j = 0; j < len; j++) {
        good_str[ctx.i][j] = str[*(ctx.k)];
        (*(ctx.k))++;
    }
}

static bool allocate_and_copy_word(const char *str,
    char **good_str, int len, copy_ctx_t ctx)
{
    good_str[ctx.i] = malloc(sizeof(char) * (len + 1));
    if (!good_str[ctx.i]) {
        for (int l = 0; l < ctx.i; l++)
            free(good_str[l]);
        free(good_str);
        return false;
    }
    copy_word_chars(str, good_str, len, ctx);
    good_str[ctx.i][len] = '\0';
    (*(ctx.k))++;
    return true;
}

static bool fill_word(word_array_ctx_t *ctx, int i)
{
    length_ctx_t lctx = { .j = ctx->j, .k = *(ctx->k), .len = ctx->len };
    copy_ctx_t cctx = { .i = i, .k = ctx->k };

    calculate_word_length(ctx->str, ctx->separator, lctx);
    return allocate_and_copy_word(ctx->str, ctx->dest, *(ctx->len), cctx);
}

char **my_str_to_word_array_2(const char *str, char separator)
{
    int nbr_str = measure_str(str, separator);
    char **good_str = malloc(sizeof(char *) * (nbr_str + 1));
    int j = 0;
    int k = 0;
    int i = 0;
    int len = 0;
    word_array_ctx_t ctx = {
        .dest = good_str, .str = str, .separator = separator,
        .j = &j, .k = &k, .len = &len
    };

    if (!good_str)
        return NULL;
    for (i = 0; i < nbr_str; i++) {
        if (!fill_word(&ctx, i))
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
