/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** print_map.c
*/


#include "include/myset.h"

static void fill_square_row(char **map, square_t *sq, int y, int cols)
{
    int x = 0;
    int top;
    int left;
    int right;

    if (!map || !sq)
        return;
    top = (sq->y - sq->size + 1 >= 0) ? sq->y - sq->size + 1 : 0;
    left = (sq->x - sq->size + 1 >= 0) ? sq->x - sq->size + 1 : 0;
    right = (sq->x < cols) ? sq->x : cols - 1;
    while (x < cols && map[y][x] != '\0') {
        if (y >= top && y <= sq->y && x >= left && x <= right)
            map[y][x] = 'x';
        x++;
    }
}

void print_result(char **map, square_t *sq, int rows, int cols)
{
    int y = 0;

    if (!map || !sq)
        return;
    while (y < rows && map[y]) {
        fill_square_row(map, sq, y, cols);
        my_putstr(map[y]);
        my_putchar('\n');
        y++;
    }
}
