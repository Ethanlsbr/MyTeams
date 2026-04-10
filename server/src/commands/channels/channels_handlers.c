/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** channels_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "channels.h"
#include "protocol_codes.h"

static channel_t *find_channel(channel_t *channels, char *arg)
{
    channel_t *curr = channels;

    while ((curr) && (strcasecmp(curr->name, arg) != 0) &&
        (strcasecmp(curr->id, arg) != 0))
            curr = curr->next;
    return curr;
}

static channel_t *create_and_find_channel(server_t *srv, client_t *cli,
    char *name, char *desc)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    if (!channels_create(team, name, desc)) {
        dprintf(cli->socket_fd, "%s Channel creation failed\n",
            CODE_SERVER_ERROR);
        return NULL;
    }
    return find_channel(team->channels, name);
}

void handle_channels_list(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;

    (void)cmd;
    if (!cli->logged)
        return (void)dprintf(cli->socket_fd, "%s Not logged in\n",
            CODE_FORBIDDEN);
    if (cli->team_ctx[0] == '\0')
        return (void)dprintf(cli->socket_fd, "%s No team selected\n",
            CODE_FORBIDDEN);
    team = get_team_by_id(srv->data->teams, cli->team_ctx);
    if (!team)
        return (void)dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND);
    for (channel_t *curr = team->channels; curr; curr = curr->next) {
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
            CODE_SUCCESS, curr->id, curr->name, curr->desc);
    }
}

static bool validate_and_get_team_for_create(server_t *srv,
    client_t *cli)
{
    (void)srv;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return false;
    }
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return false;
    }
    return true;
}

void handle_channels_create(server_t *srv, client_t *cli, command_t *cmd)
{
    channel_t *channel;

    if (cmd->arg_count != 2) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if (!validate_and_get_team_for_create(srv, cli))
        return;
    channel = create_and_find_channel(srv, cli, cmd->args[0], cmd->args[1]);
    if (!channel) {
        dprintf(cli->socket_fd, "%s Channel creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_CREATED,
        channel->id, channel->name, channel->desc);
}

static channel_t *get_channel_from_team(server_t *srv, client_t *cli,
    char *arg)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    return find_channel(team->channels, arg);
}

static bool validate_info_request(client_t *cli, command_t *cmd)
{
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return false;
    }
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return false;
    }
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return false;
    }
    return true;
}

void handle_channels_info(server_t *srv, client_t *cli, command_t *cmd)
{
    channel_t *channel;

    if (!validate_info_request(cli, cmd))
        return;
    channel = get_channel_from_team(srv, cli, cmd->args[0]);
    if (!channel) {
        dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_INFO,
        channel->id, channel->name, channel->desc);
}
