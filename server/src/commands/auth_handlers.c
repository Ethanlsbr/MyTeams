/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** auth_handlers.c
*/

#include "router.h"
#include "user.h"
#include "protocol_codes.h"

void handle_login(server_t *srv, client_t *cli, command_t *cmd)
{
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if (user_login(&srv->data->users, cmd->args[0])) {
        cli->logged = true;
        // On cherchera l'ID plus tard, pour l'instant on valide la connexion
        dprintf(cli->socket_fd, "%s Login successful\n", CODE_AUTH_OK);
    } else {
        dprintf(cli->socket_fd, "%s Login failed\n", CODE_SERVER_ERROR);
    }
}

void handle_logout(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)srv;
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    cli->logged = false;
    dprintf(cli->socket_fd, "%s Logout successful\n", CODE_LOGOUT);
}

void handle_users(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    list_all_user(srv->data->users, cli->socket_fd);
}
