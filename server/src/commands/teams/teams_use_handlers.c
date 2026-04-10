/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_use_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "protocol_codes.h"

bool validate_use_args(client_t *cli, command_t *cmd)
{
    if (cli->team_ctx[0] == '\0')
        return (cmd->arg_count == 1);
    if (cli->chan_ctx[0] == '\0')
        return ((cmd->arg_count >= 1) && (cmd->arg_count <= 2));
    if (cli->thread_ctx[0] == '\0')
        return ((cmd->arg_count >= 1) && (cmd->arg_count <= 3));
    return (cmd->arg_count == 0);
}

bool use_team_nav(server_t *srv, client_t *cli, char *arg)
{
    team_t *team = get_team_by_name(srv->data->teams, arg);

    if (!team)
        team = get_team_by_id(srv->data->teams, arg);
    if (!team)
        return (dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND)), false;
    strncpy(cli->team_ctx, team->id, UUID_STR_LEN - 1);
    cli->team_ctx[UUID_STR_LEN - 1] = '\0';
    cli->chan_ctx[0] = '\0';
    cli->thread_ctx[0] = '\0';
    dprintf(cli->socket_fd, "%s \"%s\"\n", CODE_USE, team->id);
    return true;
}

bool use_channel_nav(server_t *srv, client_t *cli, char *arg)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);
    channel_t *channel;

    if (!team)
        return (dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND)), false;
    channel = team->channels;
    while ((channel) && (strcasecmp(channel->name, arg) != 0) &&
        (strcasecmp(channel->id, arg) != 0))
            channel = channel->next;
    if (!channel)
        return (dprintf(cli->socket_fd, "%s Channel not found\n",
            CODE_NOT_FOUND)), false;
    strncpy(cli->chan_ctx, channel->id, UUID_STR_LEN - 1);
    cli->chan_ctx[UUID_STR_LEN - 1] = '\0';
    cli->thread_ctx[0] = '\0';
    dprintf(cli->socket_fd, "%s \"%s\"\n", CODE_USE, cli->team_ctx);
    return true;
}

static thread_t *find_thread_in_channel(channel_t *channel, char *arg)
{
    thread_t *thread = channel->threads;

    while ((thread) && (strcasecmp(thread->title, arg) != 0) &&
        (strcasecmp(thread->id, arg) != 0))
            thread = thread->next;
    return thread;
}

static channel_t *find_channel_for_thread(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);
    channel_t *channel;

    if (!team)
        return (dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND)), NULL;
    channel = team->channels;
    while ((channel) && (strcasecmp(channel->id, cli->chan_ctx) != 0))
        channel = channel->next;
    if (!channel)
        dprintf(cli->socket_fd, "%s No channel context\n", CODE_FORBIDDEN);
    return channel;
}

bool use_thread_nav(server_t *srv, client_t *cli, char *arg)
{
    channel_t *channel = find_channel_for_thread(srv, cli);
    thread_t *thread;

    if (!channel)
        return false;
    thread = find_thread_in_channel(channel, arg);
    if (!thread)
        return (dprintf(cli->socket_fd, "%s Thread not found\n",
            CODE_NOT_FOUND)), false;
    strncpy(cli->thread_ctx, thread->id, UUID_STR_LEN - 1);
    cli->thread_ctx[UUID_STR_LEN - 1] = '\0';
    dprintf(cli->socket_fd, "%s \"%s\"\n", CODE_USE, cli->team_ctx);
    return true;
}

void handle_use(server_t *srv, client_t *cli, command_t *cmd)
{
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (!validate_use_args(cli, cmd)) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if ((cli->team_ctx[0] == '\0') || (cmd->arg_count == 1)) {
        use_team_nav(srv, cli, cmd->args[0]);
    } else if ((cmd->arg_count >= 2) &&
        (use_channel_nav(srv, cli, cmd->args[1]))) {
            if (cmd->arg_count >= 3)
                use_thread_nav(srv, cli, cmd->args[2]);
    }
}
