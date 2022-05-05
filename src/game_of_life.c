/*
** EPITECH PROJECT, 2022
** stumper6
** File description:
** game of life
*/

#include "game.h"
#include <stdlib.h>
#include <string.h>

static int check_the_x(char **map, game_t *grid_info, int y, int x)
{
    int count = 0;

    if (x - 1 >= 0)
        if (map[y][x - 1] == 'X')
            count++;
    if (map[y][x] == 'X')
        count++;
    if (x + 1 < grid_info->width)
        if (map[y][x + 1] == 'X')
            count++;
    return count;
}

static int count_neighbours(char **map, game_t *grid_info, int x, int y)
{
    int neighbours = 0;

    if (y + 1 < grid_info->height)
        neighbours += check_the_x(map, grid_info, y + 1, x);
    if (y - 1 >= 0)
        neighbours += check_the_x(map, grid_info, y - 1, x);
    neighbours += check_the_x(map, grid_info, y, x);
    if (map[y][x] == 'X')
        neighbours--;
    return neighbours;
}

static char determine_cell(game_t *grid_info, int i, int j)
{
    int neighbours = 0;

    neighbours = count_neighbours(grid_info->gen, grid_info, j, i);
    if (grid_info->gen[i][j] == '.' && neighbours == 3)
        return 'X';
    if (grid_info->gen[i][j] == 'X' && neighbours < 2)
        return '.';
    if (grid_info->gen[i][j] == 'X' && neighbours > 3)
        return '.';
    return grid_info->gen[i][j];
}

static char **next_gen(game_t *grid_info)
{
    char **new_gen = NULL;
    int i = 0;
    int j = 0;

    new_gen = malloc(sizeof(char *) * (grid_info->height + 1));
    if (new_gen == NULL)
        return NULL;
    for (i = 0; grid_info->gen[i] != NULL; i++) {
        new_gen[i] = malloc(sizeof(char) * (grid_info->width + 1));
        if (new_gen[i] == NULL)
            return NULL;
        for (j = 0; grid_info->gen[i][j] != '\0'; j++)
            new_gen[i][j] = '.';
        new_gen[i][j] = '\0';
    }
    new_gen[i] = NULL;
    for (int i = 0; grid_info->gen[i] != NULL; i++) {
        for (int j = 0; grid_info->gen[i][j] != '\0'; j++) {
            new_gen[i][j] = determine_cell(grid_info, i, j);
        }
    }
    return new_gen;
}

void game_of_life(game_t *grid_info, int gen)
{
    for (int i = 0; i < gen; i++) {
        grid_info->gen = next_gen(grid_info);
    }
    return;
}
