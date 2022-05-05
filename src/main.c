/*
** EPITECH PROJECT, 2022
** 
** File description:
** 
*/

#include "game.h"
#include <stdlib.h>
#include <stdio.h>

int main(int ac, char **av)
{
    game_t *grid_info = NULL;

    if (ac != 3)
        return 84;
    grid_info = malloc(sizeof(game_t));
    grid_info->gen = create_map_from_file(av[1], grid_info);
    if (grid_info->gen == NULL)
        return 84;
    game_of_life(grid_info, atoi(av[2]));
    for (int i = 0; grid_info->gen[i] != NULL; i++) {
        printf("%s\n", grid_info->gen[i]);
    }
    return 0;
}
