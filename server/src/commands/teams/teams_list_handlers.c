/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_list_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "protocol_codes.h"

void handle_teams_list(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    list_all_teams(srv->data->teams, cli->socket_fd);
}
