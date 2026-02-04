/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** utils.c
*/
#include <unistd.h>
#include <stdlib.h>

int my_strlen(const char *str)
{
    int i = 0;

    while (str && str[i])
        i++;
    return i;
}

void my_putchar(char c)
{
    write(1, &c, 1);
}

void my_putstr(const char *str)
{
    int len;

    if (!str)
        return;
    len = my_strlen(str);
    write(1, str, len);
}

int my_getnbr(const char *str)
{
    int i = 0;
    int sign = 1;
    int result = 0;

    if (!str)
        return 0;
    if (str[0] == '-') {
        sign = -1;
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result * sign;
}

static int is_separator(char c)
{
    return (c == '\n');
}

static int count_words(const char *str)
{
    int count;
    int i;
    int in_word;

    count = 0;
    i = 0;
    in_word = 0;
    while (str[i] != '\0') {
        if (is_separator(str[i]))
            in_word = 0;
        if (in_word == 0) {
            in_word = 1;
            count++;
        }
        i++;
    }
    return count;
}

static char *dup_word(const char *str, int start, int end)
{
    char *word;
    int len;
    int i;

    len = end - start;
    i = 0;
    word = malloc(sizeof(char) * (len + 1));
    if (!word)
        return NULL;
    while (i < len) {
        word[i] = str[start + i];
        i++;
    }
    word[i] = '\0';
    return word;
}

char **my_str_to_word_array(const char *str)
{
    char **array;
    int i = 0;
    int start;
    int w = 0;
    int word_count = count_words(str);

    start = -1;
    array = malloc(sizeof(char *) * (word_count + 1));
    while (str[i] != '\0') {
        if (!is_separator(str[i]) && start == -1)
            start = i;
        if ((is_separator(str[i]) || str[i + 1] == '\0') && start != -1) {
            array[w] = dup_word(str, start, (is_separator(str[i]) ? i : i + 1));
            w++;
            start = -1;
        }
        i++;
    }
    array[w] = NULL;
    return array;
}
