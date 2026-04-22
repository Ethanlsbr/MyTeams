/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "subscription.h"
#include "protocol_codes.h"
#include "teams_handlers.h"

static void broadcast_reply_event(server_t *srv, client_t *author,
    const char *thread_id, const char *body)
{
    client_t *curr = srv->clients;
    team_t *team = get_team_by_id(srv->data->teams, author->team_ctx);

    if (!team)
        return;
    while (curr) {
        if (curr->logged && (strcasecmp(curr->user_id, author->user_id) != 0) &&
            has_subscription(team, curr->user_id)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\" \"%s\" \"%s\"\n",
                CODE_CREATED, team->id, thread_id, author->user_id, body);
        }
        curr = curr->next;
    }
}

static void broadcast_team_created(server_t *srv, client_t *author,
    const char *team_id, const char *team_name, const char *team_desc)
{
    client_t *curr = srv->clients;

    while (curr) {
        if (curr->logged && (strcasecmp(curr->user_id, author->user_id) != 0)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\" \"%s\" \"%s\"\n",
                CODE_CREATED, "TEAM", team_id, team_name, team_desc);
        }
        curr = curr->next;
    }
}

static void broadcast_channel_created(server_t *srv, client_t *author,
    const char *team_id, const char *channel_id, const char *channel_name)
{
    client_t *curr = srv->clients;
    team_t *team = get_team_by_id(srv->data->teams, team_id);

    if (!team)
        return;
    while (curr) {
        if (curr->logged && (strcasecmp(curr->user_id, author->user_id) != 0) &&
            has_subscription(team, curr->user_id)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\" \"%s\" \"%s\"\n",
                CODE_CREATED, "CHANNEL", team_id, channel_id, channel_name);
        }
        curr = curr->next;
    }
}

static void broadcast_thread_created(server_t *srv, client_t *author,
    const char *team_id, const char *channel_id, const char *thread_id,
    const char *thread_title, const char *thread_body)
{
    client_t *curr = srv->clients;
    team_t *team = get_team_by_id(srv->data->teams, team_id);

    if (!team)
        return;
    while (curr) {
        if (curr->logged && (strcasecmp(curr->user_id, author->user_id) != 0) &&
            has_subscription(team, curr->user_id)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\" \"%s\" \"%s\" \"%s\" \"%s\"\n",
                CODE_CREATED, "THREAD", team_id, channel_id, thread_id, 
                thread_title, thread_body);
        }
        curr = curr->next;
    }
}

static bool ensure_team_subscription(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!team)
        return (dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND)), false;
    if (!has_subscription(team, cli->user_id))
        return (dprintf(cli->socket_fd, "%s Not subscribed\n",
            CODE_FORBIDDEN)), false;
    return true;
}

static thread_t *find_thread_ctx(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);
    channel_t *channel;
    thread_t *thread;

    if (!team)
        return (dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND)), NULL;
    channel = team->channels;
    while ((channel) && (strcasecmp(channel->id, cli->chan_ctx) != 0))
        channel = channel->next;
    if (!channel)
        return (dprintf(cli->socket_fd, "%s Channel not found\n",
            CODE_NOT_FOUND)), NULL;
    thread = channel->threads;
    while ((thread) && (strcasecmp(thread->id, cli->thread_ctx) != 0))
        thread = thread->next;
    if (!thread)
        dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
    return thread;
}

static bool send_reply(server_t *srv, client_t *cli, thread_t *thread,
    char *body)
{
    comment_t *comment;

    if (!comments_create(&thread->comments, body, cli->user_id))
        return (dprintf(cli->socket_fd, "%s Comment creation failed\n",
            CODE_SERVER_ERROR)), false;
    comment = thread->comments;
    while ((comment) && (comment->next))
        comment = comment->next;
    if (!comment)
        return (dprintf(cli->socket_fd, "%s Comment creation failed\n",
            CODE_SERVER_ERROR)), false;
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_CREATED,
        comment->id, comment->content);
    server_event_reply_created(thread->id, cli->user_id, body);
    broadcast_reply_event(srv, cli, thread->id, body);
    return true;
}

static bool create_reply(server_t *srv, client_t *cli, char *body)
{
    thread_t *thread = find_thread_ctx(srv, cli);

    if (!ensure_team_subscription(srv, cli))
        return false;
    if (!thread)
        return false;
    return send_reply(srv, cli, thread, body);
}

static channel_t *find_team_channel(server_t *srv, client_t *cli)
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
        dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
    return channel;
}

static bool send_thread(server_t *srv, client_t *cli, channel_t *channel,
    char *title, char *body)
{
    thread_t *thread;
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!threads_create(&channel->threads, title, body, cli->user_id))
        return (dprintf(cli->socket_fd, "%s Thread creation failed\n",
            CODE_SERVER_ERROR)), false;
    thread = get_thread_by_title(channel->threads, title);
    if (!thread)
        return (dprintf(cli->socket_fd, "%s Thread creation failed\n",
            CODE_SERVER_ERROR)), false;
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_CREATED,
        thread->id, thread->title, thread->body);
    server_event_thread_created(channel->id, thread->id, cli->user_id,
        title, body);
    if (team)
        broadcast_thread_created(srv, cli, team->id, channel->id, 
            thread->id, thread->title, thread->body);
    return true;
}

static bool create_thread_in_channel(server_t *srv, client_t *cli,
    char *title, char *body)
{
    channel_t *channel = find_team_channel(srv, cli);

    if (!ensure_team_subscription(srv, cli))
        return false;
    if (!channel)
        return false;
    return send_thread(srv, cli, channel, title, body);
}

static bool create_channel_in_team(server_t *srv, client_t *cli,
    char *name, char *desc)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);
    channel_t *channel;

    if (!team)
        return (dprintf(cli->socket_fd, "%s Team not found\n",
            CODE_NOT_FOUND)), false;
    if (!channels_create(team, name, desc))
        return (dprintf(cli->socket_fd, "%s Channel creation failed\n",
            CODE_SERVER_ERROR)), false;
    channel = team->channels;
    while ((channel) && (strcasecmp(channel->name, name) != 0))
        channel = channel->next;
    if (!channel)
        return (dprintf(cli->socket_fd, "%s Channel creation failed\n",
            CODE_SERVER_ERROR)), false;
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_CREATED,
        channel->id, channel->name, channel->desc);
    broadcast_channel_created(srv, cli, team->id, channel->id, channel->name);
    return true;
}

static bool create_team_root(server_t *srv, client_t *cli,
    char *name, char *desc)
{
    team_t *team;
    channel_t *default_channel;

    if (!teams_create(&srv->data->teams, name, desc, cli->user_id))
        return (dprintf(cli->socket_fd, "%s Team creation failed\n",
            CODE_SERVER_ERROR)), false;
    team = get_team_by_name(srv->data->teams, name);
    if (!team)
        return (dprintf(cli->socket_fd, "%s Team creation failed\n",
            CODE_SERVER_ERROR)), false;
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_CREATED,
        team->id, team->name, team->desc);
    default_channel = team->channels;
    if (default_channel)
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\" \"%s\"\n",
            CODE_CREATED, "CHANNEL", team->id, default_channel->id,
            default_channel->name);

    broadcast_team_created(srv, cli, team->id, team->name, team->desc);
    return true;
}

static bool create_based_on_context(server_t *srv, client_t *cli,
    command_t *cmd)
{
    if ((cli->team_ctx[0] != '\0') && (cli->chan_ctx[0] != '\0') &&
        (cli->thread_ctx[0] != '\0')) {
        if (cmd->arg_count != 1)
            return false;
        return create_reply(srv, cli, cmd->args[0]);
    }
    if (cmd->arg_count != 2)
        return false;
    if ((cli->team_ctx[0] != '\0') && (cli->chan_ctx[0] != '\0'))
        return create_thread_in_channel(srv, cli, cmd->args[0], cmd->args[1]);
    if (cli->team_ctx[0] != '\0')
        return create_channel_in_team(srv, cli, cmd->args[0], cmd->args[1]);
    else
        return create_team_root(srv, cli, cmd->args[0], cmd->args[1]);
}

void handle_teams_create(server_t *srv, client_t *cli, command_t *cmd)
{
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (!create_based_on_context(srv, cli, cmd))
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
}
