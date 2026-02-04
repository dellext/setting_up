/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** generate_map.c
*/

#include "include/myset.h"

static int check_params(int size, const char *charset)
{
    if (size <= 0 || !charset)
        return 1;
    if (my_strlen(charset) == 0)
        return 1;
    return 0;
}

static char *make_line(const char *charset, int len, int size, int i)
{
    char *line = malloc(size + 1);
    int j = 0;

    if (!line)
        return NULL;
    while (j < size) {
        line[j] = charset[(i * size + j) % len];
        j++;
    }
    line[j] = '\0';
    return line;
}

char **generate_map(int size, const char *charset, int *rows, int *cols)
{
    char **map;
    int i = 0;
    int len = my_strlen(charset);

    if (check_params(size, charset))
        return NULL;
    map = malloc(sizeof(char *) * (size + 1));
    if (!map)
        return NULL;
    while (i < size) {
        map[i] = make_line(charset, len, size, i);
        if (!map[i])
            return NULL;
        i++;
    }
    map[i] = NULL;
    *rows = size;
    *cols = size;
    return map;
}
