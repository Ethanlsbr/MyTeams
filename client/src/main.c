/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** main.c (Minimal client for CI/CD)
*/

#include <stdio.h>
#include <stdlib.h>

static int print_usage(const char *bin)
{
    printf("USAGE: %s ip port\n", bin);
    printf(
        "\tip is the server ip address on which the server socket listens\n");
    printf("\tport is the port number on which the server socket listens\n");
    return 0;
}

int main(int ac, char **av)
{
    if (ac != 3) {
        return 84;
    }
    if ((av[1][0] == '-') && (av[1][1] == 'h')) {
        return print_usage(av[0]);
    }
    printf("Client connecting to %s:%s...\n", av[1], av[2]);
    return 0;
}
