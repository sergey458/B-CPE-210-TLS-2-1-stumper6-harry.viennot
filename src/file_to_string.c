/*
** EPITECH PROJECT, 2022
** lib
** File description:
** file to string
*/

#include "game.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>

char *text_in_a_string(char *filepath)
{
    struct stat st;
    int str_size;
    int size;
    int var;
    char *string = NULL;

    stat(filepath, &st);
    size = st.st_size;
    var = open(filepath, O_RDONLY);
    string = malloc(sizeof(char) * (size + 1));
    if ((string == NULL || var == -1) || read(var, string, size) == -1)
        return (NULL);
    if (close(var) == -1)
        return (NULL);
    string[size] = '\0';
    return string;
}
