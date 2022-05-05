/*
** EPITECH PROJECT, 2022
** 
** File description:
** 
*/

#include "game.h"

int main(int ac, char **av)
{
    game_t *grid_info = NULL;

    grid_info = malloc(sizof(game_t));
    grid_info->gen = create_map_from_file(av[1]);
    game_of_life(grid_info, av[2]);

    return 0;
}
