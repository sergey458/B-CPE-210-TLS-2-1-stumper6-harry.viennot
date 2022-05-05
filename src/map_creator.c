/*
** EPITECH PROJECT, 2022
** MAP CREATOR
** File description:
** MAP CREATOR
*/
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char *open_read_file(char *path)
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

int calculate_row(char *content)
{
    int row = 0;

    for (int i = 0; content[i] != '\0'; i++)
        if (content[i] == '\n')
            row++;
    return row;
}

char **fill_map(char *path)
{
    char *content = NULL;
    char **map = NULL;
    int col = 0;
    int row = 0;
    int k = 0;

    content = open_read_file(path);
    row = calculate_row(content);
    map = malloc(sizeof(char *) * (row + 1));
    col = (strlen(content) - row) / row;
    for (int i = 0; i < row; i++) {
        map[i] = malloc(sizeof(char) * (col + 1));
        for (int j = 0; j < col; j++)
            map[i][j] = content[k++];
        k++;
        map[i][col + 1] = '\0';
    }
    map[row + 1] = NULL;
    return map;
}

char **create_map_from_file(char *path)
{
    char **map = NULL;
    char *content = NULL;
    int col = 0;
    int row = 0;

    if (open(path, O_RDONLY) == -1)
        exit(84);
    content = open_read_file(path);
    for (int i = 0; content[i] != '\0'; i++) {
        if (content[i] != '.' && content[i] != 'X' && content[i] != '\n')
            exit(84);
        col++;
        if (content[i] == '\n') {
            row++;
            if (col % row != 0)
                exit(84);
        }
    }
    map = fill_map(path);
    return map;
}

int main(void)
{
    char path[] = "my_earth.txt";
    char **map = create_map_from_file(path);

    for (int i = 0; map[i] != NULL; i++)
        printf("%s\n", map[i]);
    return 0;
}
