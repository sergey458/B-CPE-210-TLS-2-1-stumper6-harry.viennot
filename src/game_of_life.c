/*
** EPITECH PROJECT, 2022
** stumper6
** File description:
** game of life
*/

#include "game.h"
#include <stdlib.h>
#include <string.h>

static int my_arraylen(char **array)
{
    int i = 0;

    for (i = 0; array[i] != NULL; i++);
    return i;
}

static int count_neighbours(char **map, game_t *grid_info, int x, int y)
{
    int neighbours = 0;

    if (y + 1 < grid_info->height && map[y + 1][x] == 'X')
        neighbours++;
    if (y - 1 >= 0 && map[y - 1][x] == 'X')
        neighbours++;
    for (int xa = x - 1; xa <= x + 1; xa = xa + 2) {
        if (xa < 0 || xa >= grid_info->width)
            continue;
        if (y - 1 >= 0 && map[y - 1][xa] == 'X')
            neighbours++;
        if (map[y][xa] == 'X')
            neighbours++;
        if (y + 1 < grid_info->height && map[y + 1][xa] == 'X')
            neighbours++;
    }
    return neighbours;
}

static char determine_cell(game_t *grid_info, int i, int j)
{
    int neighbours = 0;

    neighbours = count_neighbours(grid_info->gen, grid_info, i, j);
    if (grid_info->gen[i][j] == '.' && neighbours == 3)
        return 'X';
    if (grid_info->gen[i][j] == 'X' && (neighbours < 3 && neighbours > 3))
        return '.';
    return grid_info->gen[i][j];
}

static char **next_gen(game_t *grid_info)
{
    char **new_gen = NULL;
    int i = 0;
    int j = 0;

    new_gen = malloc(sizeof(char *) * (grid_info->height + 1));
    for (i = 0; grid_info->gen[i] != NULL; i++) {
        new_gen[i] = malloc(sizeof(char) * (grid_info->width + 1));
        for (j = 0; grid_info->gen[i][j] != '\0'; j++)
            new_gen[i][j] = '.';
        new_gen[i][j] = '\0';
    }
    new_gen[i] = NULL;
    for (int i = 0; new_gen[i] != NULL; i++)
        printf("%s\n", new_gen);
    for (int i = 0; grid_info->gen[i] != NULL; i++) {
        for (int j = 0; grid_info->gen[i][j] != '\0'; j++) {
            new_gen[i][j] = determine_cell(grid_info, i, j);
        }
    }
    return new_gen;
}

void game_of_life(game_t *grid_info, int gen)
{
    printf("height: %i width: %i", grid_info->height, grid_info->width);
    for (int i = 0; i < gen; i++) {
        grid_info->gen = next_gen(grid_info);
    }
    return;
}
