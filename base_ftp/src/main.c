/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** main.c
*/

#include "myftp.h"

int main(int ac, char **av)
{
    char *root_path;

    if (ac != 3) {
        fprintf(stderr, "USAGE: %s port path\n", av[0]);
        return (ERROR);
    }
    if (chdir(av[2]) < 0) {
        perror("chdir");
        return (ERROR);
    }
    root_path = getcwd(NULL, 0);
    return (start_server(atoi(av[1]), root_path));
}

//return (start_server(atoi(av[1]), av[2]));
