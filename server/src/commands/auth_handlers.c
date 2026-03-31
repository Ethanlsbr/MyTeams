/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** auth_handlers.c
*/

#include "router.h"
#include "user.h"

//todo id mais mtn valide connexion uniquement
void handle_login(server_t *srv, client_t *cli, command_t *cmd)
{
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "501 Parameters error\n");
        return;
    }
    if (user_login(&srv->data->users, cmd->args[0])) {
        cli->logged = true;
        dprintf(cli->socket_fd, "200 Login successful\n");
    } else {
        dprintf(cli->socket_fd, "500 Login failed\n");
    }
}

void handle_logout(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)srv;
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "401 Not logged in\n");
        return;
    }
    cli->logged = false;
    dprintf(cli->socket_fd, "200 Logout successful\n");
}

void handle_users(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "401 Not logged in\n");
        return;
    }
    list_all_user(srv->data->users, cli->socket_fd);
}
