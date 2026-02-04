/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** main.c
*/

#include "include/myset.h"

int main(int argc, char **argv)
{
    int rows = 0;
    int cols = 0;
    char **map = NULL;
    square_t sq = {0, 0, 0};

    if (argc == 2)
        map = load_map(argv[1], &rows, &cols);
    else if (argc == 3)
        map = generate_map(my_getnbr(argv[1]), argv[2], &rows, &cols);
    else
        return 84;
    if (!map)
        return 84;
    find_biggest_square(map, rows, cols, &sq);
    print_result(map, &sq, rows, cols);
    free_map(map, rows);
    return 0;
}
