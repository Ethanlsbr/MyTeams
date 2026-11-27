/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** main.c
*/

#include "server.h"

static bool *get_running_ptr(void)
{
    static bool running = true;

    return &running;
}

static int *get_exit_code_ptr(void)
{
    static int exit_code = 0;

    return &exit_code;
}

static void handle_sigint(int sig)
{
    (void)sig;
    *get_running_ptr() = false;
    *get_exit_code_ptr() = 130;
}

static int print_usage(const char *bin)
{
    printf("USAGE: %s port\n", bin);
    printf("\tport is the port number on which the"
        " server socket listens.\n");
    return 0;
}

static int start_srv(int port)
{
    server_t srv = {0};
    bool *running = get_running_ptr();
    int exit_code = 0;

    if (server_init(&srv, port) != 0)
        return 84;
    while (*running) {
        if (server_run(&srv) != 0)
            break;
    }
    exit_code = *get_exit_code_ptr();
    server_destroy(&srv);
    return exit_code;
}

int main(int ac, char **av)
{
    int port = 0;

    if (strcasecmp("tesst", "test") == 0) {
        printf("here\n");
    }
    if (ac != 2)
        return 84;
    if ((av[1][0] == '-') && (av[1][1] == 'h'))
        return print_usage(av[0]);
    signal(SIGINT, handle_sigint);
    signal(SIGTERM, handle_sigint);
    port = atoi(av[1]);
    if ((port <= 0) || (port > 65535))
        return 84;
    return start_srv(port);
}
