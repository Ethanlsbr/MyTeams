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

static channel_t *get_team_first_channel(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return NULL;
    }
    if (!team->channels) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        return NULL;
    }
    return team->channels;
}

static thread_t *find_thread(channel_t *channel, char *arg)
{
    thread_t *thread = get_thread_by_title(channel->threads, arg);

    if (!thread)
        thread = get_thread_by_id(channel->threads, arg);
    return thread;
}

void handle_comments(server_t *srv, client_t *cli, command_t *cmd)
{
    channel_t *channel;
    thread_t *thread;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    channel = get_team_first_channel(srv, cli);
    if (!channel)
        return;
    thread = find_thread(channel, cmd->args[0]);
    if (!thread) {
        dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
        return;
    }
    list_all_comments(thread->comments, cli->socket_fd);
}

static bool create_and_send_comment(server_t *srv, client_t *cli,
    thread_t *thread, char *content)
{
    comment_t *comment;

    (void)srv;
    if (!comments_create(&thread->comments, content, cli->user_id)) {
        dprintf(cli->socket_fd, "%s Comment creation failed\n",
            CODE_SERVER_ERROR);
        return false;
    }
    comment = thread->comments;
    while ((comment) && (comment->next))
        comment = comment->next;
    if (!comment) {
        dprintf(cli->socket_fd, "%s Comment creation failed\n",
            CODE_SERVER_ERROR);
        return false;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_CREATED, comment->id,
        comment->content);
    server_event_reply_created(thread->id, cli->user_id, comment->content);
    return true;
}

void handle_create_comment(server_t *srv, client_t *cli, command_t *cmd)
{
    channel_t *channel;
    thread_t *thread;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 2) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    channel = get_team_first_channel(srv, cli);
    if (!channel)
        return;
    thread = find_thread(channel, cmd->args[0]);
    if (!thread) {
        dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
        return;
    }
    create_and_send_comment(srv, cli, thread, cmd->args[1]);
}
