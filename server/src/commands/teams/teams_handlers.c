/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "protocol_codes.h"

void handle_teams_create(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 2) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if (!teams_create(&srv->data->teams, cmd->args[0], cmd->args[1], cli->user_id)) {
        dprintf(cli->socket_fd, "%s Team creation failed\n", CODE_SERVER_ERROR);
        return;
    }
    team = get_team_by_name(srv->data->teams, cmd->args[0]);
    if (!team) {
        dprintf(cli->socket_fd, "%s Team creation failed\n", CODE_SERVER_ERROR);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
        CODE_CREATED, team->id, team->name, team->desc);
    server_event_team_created(team->id, team->name, cli->user_id);
}

void handle_teams_list(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)cmd;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    list_all_teams(srv->data->teams, cli->socket_fd);
}

void handle_use(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    team = get_team_by_name(srv->data->teams, cmd->args[0]);
    if (!team) {
        team = get_team_by_id(srv->data->teams, cmd->args[0]);
    }
    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return;
    }
    strncpy(cli->team_ctx, team->id, UUID_STR_LEN - 1);
    cli->team_ctx[UUID_STR_LEN - 1] = '\0';
    cli->chan_ctx[0] = '\0';
    cli->thread_ctx[0] = '\0';
    dprintf(cli->socket_fd, "%s \"%s\"\n", CODE_USE, team->id);
}
