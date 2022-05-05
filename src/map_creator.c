/*
** EPITECH PROJECT, 2022
** MAP CREATOR
** File description:
** MAP CREATOR
*/

#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static int fill_map(char *path, game_t *grid_info, char *content)
{
    grid_info->gen = NULL;
    int k = 0;
    int j;
    int i;

    grid_info->gen = malloc(sizeof(char *) * (grid_info->height + 1));
    if (grid_info->gen == NULL)
        return 84;
    for (i = 0; i < grid_info->height; i++) {
        grid_info->gen[i] = malloc(sizeof(char) * (grid_info->width + 1));
        if (grid_info->gen[i] == NULL)
            return 84;
        for (j = 0; j < grid_info->width; j++)
            grid_info->gen[i][j] = content[k++];
        k++;
        grid_info->gen[i][j] = '\0';
    }
    grid_info->gen[i] = NULL;
    return 0;
}

int create_map_from_file(char *path, game_t *grid_info)
{
    char *content = NULL;
    int i = 0;

    grid_info->width = 0;
    grid_info->height = 0;
    content = text_in_a_string(path);
    if (content == NULL)
        return 84;
    for (i; content[i] != '\n'; i++);
    grid_info->width = i;
    for (i = 0; content[i] != '\0'; i++) {
        if (content[i] != '.' && content[i] != 'X' && content[i] != '\n')
            return 84;
        if (content[i] == '\n') {
            grid_info->height++;
        }
    }
    return fill_map(path, grid_info, content);
}
