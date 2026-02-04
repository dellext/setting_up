/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** read_map.c
*/


#include "include/myset.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

char *my_strdup(const char *src)
{
    int len = 0;
    char *dup;

    while (src[len])
        len++;
    dup = malloc(len + 1);
    if (!dup)
        return NULL;
    for (int i = 0; i < len; i++)
        dup[i] = src[i];
    dup[len] = '\0';
    return dup;
}

void free_array(char **array)
{
    int i = 0;

    if (!array)
        return;
    while (array[i]) {
        free(array[i]);
        i++;
    }
    free(array);
}

char *read_file(const char *path)
{
    int fd;
    struct stat st;
    char *buf;

    if (stat(path, &st) == -1)
        return NULL;
    fd = open(path, O_RDONLY);
    if (fd == -1)
        return NULL;
    buf = malloc(st.st_size + 1);
    if (!buf)
        return NULL;
    read(fd, buf, st.st_size);
    buf[st.st_size] = '\0';
    close(fd);
    return buf;
}

static char **allocate_map(char **lines, int *rows)
{
    char **map;

    *rows = my_getnbr(lines[0]);
    map = malloc(sizeof(char *) * (*rows + 1));
    if (!map)
        return NULL;
    return map;
}

static void fill_map(char **map, char **lines, int rows)
{
    int i = 0;

    while (i < rows) {
        map[i] = my_strdup(lines[i + 1]);
        i++;
    }
    map[i] = NULL;
}

static char **prepare_lines(const char *path, int *count)
{
    char *buf = read_file(path);
    char **lines;
    int i = 0;

    if (!buf)
        return NULL;
    lines = my_str_to_word_array(buf);
    if (!lines) {
        free(buf);
        return NULL;
    }
    while (lines[i])
        i++;
    *count = i;
    free(buf);
    return lines;
}

char **load_map(const char *path, int *rows, int *cols)
{
    char **lines;
    char **map;
    int count;

    lines = prepare_lines(path, &count);
    if (!lines || count <= 1)
        return NULL;
    map = allocate_map(lines, rows);
    if (!map)
        return NULL;
    if (*rows > count - 1)
        *rows = count - 1;
    fill_map(map, lines, *rows);
    *cols = map[0] ? my_strlen(map[0]) : 0;
    free_array(lines);
    return map;
}
