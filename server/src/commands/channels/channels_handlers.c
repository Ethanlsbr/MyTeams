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

static channel_t *get_channel_by_name(channel_t *channels, const char *name)
{
    channel_t *curr = channels;

    while (curr != NULL) {
        if (strcasecmp(curr->name, name) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

static channel_t *get_channel_by_id(channel_t *channels, const char *id)
{
    channel_t *curr = channels;

    while (curr != NULL) {
        if (strcasecmp(curr->id, id) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void handle_channels_list(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;

    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return;
    }
    team = get_team_by_id(srv->data->teams, cli->team_ctx);
    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return;
    }
    for (channel_t *curr = team->channels; curr; curr = curr->next) {
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_SUCCESS,
            curr->id, curr->name, curr->desc);
    }
}

void handle_channels_create(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;
    channel_t *channel;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 2) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return;
    }
    team = get_team_by_id(srv->data->teams, cli->team_ctx);
    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return;
    }
    if (!channels_create(team, cmd->args[0], cmd->args[1])) {
        dprintf(cli->socket_fd, "%s Channel creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    channel = get_channel_by_name(team->channels, cmd->args[0]);
    if (!channel) {
        dprintf(cli->socket_fd, "%s Channel creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_CREATED,
        channel->id, channel->name, channel->desc);
}

void handle_channels_info(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;
    channel_t *channel;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return;
    }
    team = get_team_by_id(srv->data->teams, cli->team_ctx);
    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return;
    }
    channel = get_channel_by_name(team->channels, cmd->args[0]);
    if (!channel) {
        channel = get_channel_by_id(team->channels, cmd->args[0]);
    }
    if (!channel) {
        dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_INFO,
        channel->id, channel->name, channel->desc);
}
