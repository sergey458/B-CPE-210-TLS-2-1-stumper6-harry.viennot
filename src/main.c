/*
** EPITECH PROJECT, 2022
** 
** File description:
** 
*/

int main(int ac, char **av)
{
    char **map = NULL;

    map = create_map_from_file(av[1]);
    map = game_of_life(map, av[2]);

    return 0;
}
