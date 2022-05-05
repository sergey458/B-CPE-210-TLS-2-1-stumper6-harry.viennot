/*
** EPITECH PROJECT, 2022
** stumper6
** File description:
** main
*/

#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int ac, char **av)
{
    game_t *grid_info = NULL;

    if (ac != 3)
        return 84;
    grid_info = malloc(sizeof(game_t));
    if (grid_info == NULL)
        return 84;
    if (create_map_from_file(av[1], grid_info) == 84)
        return 84;
    game_of_life(grid_info, atoi(av[2]));
    for (int i = 0; grid_info->gen[i] != NULL; i++) {
        printf("%s\n", grid_info->gen[i]);
        free(grid_info->gen[i]);
    }
    free(grid_info->gen);
    free(grid_info);
    return 0;
}
