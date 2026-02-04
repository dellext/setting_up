/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** free_map.c
*/


#include "include/myset.h"

void free_map(char **map, int rows)
{
    int i = 0;

    while (i < rows) {
        free(map[i]);
        i++;
    }
    free(map);
}
