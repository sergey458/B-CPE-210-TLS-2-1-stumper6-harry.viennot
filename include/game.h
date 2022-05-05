/*
** EPITECH PROJECT, 2022
** stumper6
** File description:
** include
*/

#ifndef GAME_OF_LIFE_H_
    #define GAME_OF_LIFE_H_

    #include <stdlib.h>

typedef struct game_s {
    char **gen;
    int height;
    int width;
} game_t;

char *text_in_a_string(char *filepath);
void game_of_life(game_t *grid_info, int gen);
int create_map_from_file(char *path, game_t *grid_info);

#endif
