/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** comment_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "thread.h"
#include "protocol_codes.h"

static channel_t *get_selected_channel(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);
    channel_t *channel;

    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    if (cli->chan_ctx[0] == '\0')
        return team->channels;
    channel = team->channels;
    while (channel) {
        if ((strcasecmp(channel->id, cli->chan_ctx) == 0) ||
            (strcasecmp(channel->name, cli->chan_ctx) == 0))
            return channel;
        channel = channel->next;
    }
    dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
    return NULL;
}

static thread_t *find_thread(channel_t *channel, char *arg)
{
    thread_t *thread = get_thread_by_title(channel->threads, arg);

    if (!thread)
        thread = get_thread_by_id(channel->threads, arg);
    return thread;
}

static thread_t *get_selected_thread(server_t *srv, client_t *cli)
{
    channel_t *channel = get_selected_channel(srv, cli);

    if (!channel || cli->thread_ctx[0] == '\0')
        return NULL;
    return get_thread_by_id(channel->threads, cli->thread_ctx);
}

void handle_comments(server_t *srv, client_t *cli, command_t *cmd)
{
    channel_t *channel;
    thread_t *thread;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count > 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if (cmd->arg_count == 0) {
        thread = get_selected_thread(srv, cli);
        if (!thread) {
            dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
            return;
        }
        list_all_comments(thread->comments, cli->socket_fd);
        return;
    }
    channel = get_selected_channel(srv, cli);
    if (!channel)
        return;
    thread = find_thread(channel, cmd->args[0]);
    if (!thread) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
        return;
    }
    list_all_comments(thread->comments, cli->socket_fd);
}
