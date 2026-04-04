/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** main.cpp
*/

#include "client.hpp"

static int print_usage(const char *bin)
{
    std:: cout << "USAGE: " << bin << " ip port\n"
              << "\tip is the server ip address on which the server socket listens\n"
              << "\tport is the port number on which the server socket listens\n";
    return 0;
}
int main(int ac, char **av)
{
    std:: string ip;
    int port = 0;
    if (ac != 3)
        return 84;
    ip = av[1];
    if (ip == "-h")
        return print_usage(av[0]);
    try {
        port = std:: stoi(av[2]);
        myteams::Client client(ip, port);
        client.run();
    } catch (const std:: exception& e) {
        std:: cerr << "Error: " << e.what() << std:: endl;
        return 84;
    }
    return 0;
}
