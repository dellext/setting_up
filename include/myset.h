/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** myset.h
*/

#ifndef MYSET_H
    #define MYSET_H

    #include <stdlib.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/stat.h>


typedef struct {
    int x;
    int y;
    int size;
} square_t;

typedef struct dp_data_s {
    char **map;
    int **dp;
    int rows;
    int cols;
} dp_data_t;

char *read_file(const char *path);
char **load_map(const char *path, int *rows, int *cols);
char **generate_map(int size, const char *charset, int *rows, int *cols);
void find_biggest_square(char **map, int rows, int cols, square_t *square);
void print_result(char **map, square_t *square, int rows, int cols);
void free_map(char **map, int rows);
int my_strlen(const char *str);
void my_putchar(char c);
void my_putstr(const char *str);
int my_getnbr(const char *str);
char **my_str_to_word_array(const char *str);
void my_putnbr(int nb);

#endif
