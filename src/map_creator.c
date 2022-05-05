/*
** EPITECH PROJECT, 2022
** MAP CREATOR
** File description:
** MAP CREATOR
*/

#include "game.h"
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static char *open_read_file(char *path)
{
    FILE *fichier = NULL;
    int fd = 0;
    int size = 0;
    char *content = NULL;

    fd = open(path, O_RDONLY);
    size = lseek(fd, 0, SEEK_END);
    content = malloc(sizeof(char) * (size + 1));
    fichier = fopen(path, "r");
    fread(content, size, 1, fichier);
    close(fd);
    fclose(fichier);
    return content;
}

static char **fill_map(char *path, game_t *grid_info, char *content)
{
    char **map = NULL;
    int k = 0;
    int j;
    int i;

    map = malloc(sizeof(char *) * (grid_info->height + 1));
    for (i = 0; i < grid_info->height; i++) {
        map[i] = malloc(sizeof(char) * (grid_info->width));
        for (j = 0; j < grid_info->width; j++)
            map[i][j] = content[k++];
        k++;
        map[i][j] = '\0';
    }
    map[i] = NULL;
    return map;
}

char **create_map_from_file(char *path, game_t *grid_info)
{
    char **map = NULL;
    char *content = NULL;
    int i = 0;
    
    grid_info->width = 0;
    grid_info->height = 0;
    if (open(path, O_RDONLY) == -1)
        return NULL;
    content = open_read_file(path);
    for (i; content[i] != '\n'; i++);
    grid_info->width = i;
    for (i = 0; content[i] != '\0'; i++) {
        if (content[i] != '.' && content[i] != 'X' && content[i] != '\n')
            return NULL;
        if (content[i] == '\n') {
            grid_info->height++;
        }
    }
    map = fill_map(path, grid_info, content);
    return map;
}
