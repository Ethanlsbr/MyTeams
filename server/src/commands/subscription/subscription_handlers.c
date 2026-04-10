/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** subscription_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "subscription.h"
#include "user.h"
#include "protocol_codes.h"

static team_t *find_team(server_t *srv, client_t *cli, char *arg)
{
    team_t *team = get_team_by_name(srv->data->teams, arg);

    if (!team)
        team = get_team_by_id(srv->data->teams, arg);
    if (!team)
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
    return team;
}

static bool process_subscribe(server_t *srv, client_t *cli, team_t *team)
{
    (void)srv;
    if (has_subscription(team, cli->user_id)) {
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n",
            CODE_SUBSCRIBE, team->id, cli->user_id);
        return true;
    }
    if (!add_subscription(team, cli->user_id)) {
        dprintf(cli->socket_fd, "%s Subscription failed\n",
            CODE_SERVER_ERROR);
        return false;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_SUBSCRIBE,
        team->id, cli->user_id);
    server_event_user_subscribed(team->id, cli->user_id);
    return true;
}

void handle_subscribe(server_t *srv, client_t *cli, command_t *cmd)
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
    team = find_team(srv, cli, cmd->args[0]);
    if (team)
        process_subscribe(srv, cli, team);
}

static bool process_unsubscribe(server_t *srv, client_t *cli, team_t *team)
{
    (void)srv;
    if (!has_subscription(team, cli->user_id)) {
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_SUBSCRIBE,
            team->id, cli->user_id);
        return true;
    }
    if (!unsubscribe_user(team, cli->user_id)) {
        dprintf(cli->socket_fd, "%s Unsubscribe failed\n",
            CODE_SERVER_ERROR);
        return false;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_SUBSCRIBE,
        team->id, cli->user_id);
    server_event_user_unsubscribed(team->id, cli->user_id);
    return true;
}

void handle_unsubscribe(server_t *srv, client_t *cli, command_t *cmd)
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
    team = find_team(srv, cli, cmd->args[0]);
    if (team)
        process_unsubscribe(srv, cli, team);
}

void handle_subscribed(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count == 0) {
        get_user_subs(srv->data->teams, cli->user_id, cli->socket_fd);
        return;
    }
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    team = get_team_by_id(srv->data->teams, cmd->args[0]);
    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return;
    }
    get_team_subscribers(team, srv->data->users, cli->socket_fd);
}
