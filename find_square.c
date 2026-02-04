/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** find_square.c
*/


#include "include/myset.h"
#include <stdio.h>

static void update_square(square_t *sq, int value, int i, int j)
{
    if (value > sq->size) {
        sq->size = value;
        sq->x = j;
        sq->y = i;
    }
}

static void fill_dp_cell(char **map, int **dp, int i, int j)
{
    int min;

    dp[i][j] = 0;
    if (map[i][j] == 'o')
        return;
    dp[i][j] = 1;
    if (i > 0 && j > 0) {
        min = dp[i - 1][j];
        if (dp[i][j - 1] < min)
            min = dp[i][j - 1];
        if (dp[i - 1][j - 1] < min)
            min = dp[i - 1][j - 1];
        dp[i][j] = min + 1;
    }
}

static void compute_dp(dp_data_t *data, square_t *sq)
{
    int i = 0;
    int j;

    while (i < data->rows) {
        j = 0;
        while (j < data->cols) {
            fill_dp_cell(data->map, data->dp, i, j);
            update_square(sq, data->dp[i][j], i, j);
            j++;
        }
        i++;
    }
}

static int **alloc_dp(int rows, int cols)
{
    int **dp;
    int i = 0;
    int j;

    dp = malloc(sizeof(int *) * rows);
    if (!dp)
        return NULL;
    while (i < rows) {
        dp[i] = malloc(sizeof(int) * cols);
        if (!dp[i])
            return NULL;
        j = 0;
        while (j < cols) {
            dp[i][j] = 0;
            j++;
        }
        i++;
    }
    return dp;
}

static void free_dp(int **dp, int rows)
{
    int i = 0;

    while (i < rows) {
        free(dp[i]);
        i++;
    }
    free(dp);
}

void find_biggest_square(char **map, int rows, int cols, square_t *sq)
{
    dp_data_t data;

    sq->size = 0;
    sq->x = 0;
    sq->y = 0;
    data.map = map;
    data.rows = rows;
    data.cols = cols;
    data.dp = alloc_dp(rows, cols);
    if (!data.dp)
        return;
    compute_dp(&data, sq);
    free_dp(data.dp, rows);
}
