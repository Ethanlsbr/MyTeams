/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_use_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "protocol_codes.h"

static bool validate_use_args(client_t *cli, command_t *cmd)
{
    if (cmd->arg_count > 3)
        return false;
    if (cmd->arg_count == 0)
        return true;
    if (cli->team_ctx[0] == '\0')
        return (cmd->arg_count == 1);
    if (cli->chan_ctx[0] == '\0')
        return (cmd->arg_count <= 2);
    if (cli->thread_ctx[0] == '\0')
        return (cmd->arg_count <= 3);
    return false;
}

static team_t *find_team_ctx(server_t *srv, client_t *cli, char *arg)
{
    team_t *team = get_team_by_name(srv->data->teams, arg);

    if (!team)
        team = get_team_by_id(srv->data->teams, arg);
    if (!team)
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
    return team;
}

static channel_t *find_channel_ctx(team_t *team, char *arg)
{
    channel_t *channel = team->channels;

    while ((channel) && (strcasecmp(channel->name, arg) != 0) &&
        (strcasecmp(channel->id, arg) != 0))
        channel = channel->next;
    return channel;
}

static thread_t *find_thread_ctx(channel_t *channel, char *arg)
{
    thread_t *thread = channel->threads;

    while ((thread) && (strcasecmp(thread->title, arg) != 0) &&
        (strcasecmp(thread->id, arg) != 0))
        thread = thread->next;
    return thread;
}

void handle_use(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team = NULL;
    channel_t *channel = NULL;
    thread_t *thread = NULL;

    if (!cli->logged)
        return (void)dprintf(cli->socket_fd, "%s Not logged in\n",
            CODE_FORBIDDEN);
    if (!validate_use_args(cli, cmd))
        return (void)dprintf(cli->socket_fd, "%s Parameters error\n",
            CODE_BAD_PARAMS);
    if (cmd->arg_count == 0) {
        cli->team_ctx[0] = '\0';
        cli->chan_ctx[0] = '\0';
        cli->thread_ctx[0] = '\0';
    } else if (cli->team_ctx[0] == '\0') {
        team = find_team_ctx(srv, cli, cmd->args[0]);
        if (!team)
            return;
        strncpy(cli->team_ctx, team->id, UUID_STR_LEN - 1);
        cli->team_ctx[UUID_STR_LEN - 1] = '\0';
        cli->chan_ctx[0] = '\0';
        cli->thread_ctx[0] = '\0';
    } else if (cli->chan_ctx[0] == '\0' && cmd->arg_count >= 2) {
        team = get_team_by_id(srv->data->teams, cli->team_ctx);
        if (!team)
            return (void)dprintf(cli->socket_fd, "%s Team not found\n",
                CODE_NOT_FOUND);
        channel = find_channel_ctx(team, cmd->args[1]);
        if (!channel)
            return (void)dprintf(cli->socket_fd, "%s Channel not found\n",
                CODE_NOT_FOUND);
        strncpy(cli->chan_ctx, channel->id, UUID_STR_LEN - 1);
        cli->chan_ctx[UUID_STR_LEN - 1] = '\0';
        cli->thread_ctx[0] = '\0';
    } else if (cli->thread_ctx[0] == '\0' && cmd->arg_count >= 3) {
        team = get_team_by_id(srv->data->teams, cli->team_ctx);
        if (!team)
            return (void)dprintf(cli->socket_fd, "%s Team not found\n",
                CODE_NOT_FOUND);
        channel = team->channels;
        while ((channel) && (strcasecmp(channel->id, cli->chan_ctx) != 0))
            channel = channel->next;
        if (!channel)
            return (void)dprintf(cli->socket_fd, "%s Channel not found\n",
                CODE_NOT_FOUND);
        thread = find_thread_ctx(channel, cmd->args[2]);
        if (!thread)
            return (void)dprintf(cli->socket_fd, "%s Thread not found\n",
                CODE_NOT_FOUND);
        strncpy(cli->thread_ctx, thread->id, UUID_STR_LEN - 1);
        cli->thread_ctx[UUID_STR_LEN - 1] = '\0';
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_USE,
        cli->team_ctx, cli->chan_ctx, cli->thread_ctx);
}
