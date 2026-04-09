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

void handle_comments(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;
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
    if (cli->team_ctx[0] == '\0') {
        dprintf(cli->socket_fd, "%s No team selected\n", CODE_FORBIDDEN);
        return;
    }
    team = get_team_by_id(srv->data->teams, cli->team_ctx);
    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return;
    }
    channel = team->channels;
    if (!channel) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        return;
    }
    thread = get_thread_by_title(channel->threads, cmd->args[0]);
    if (!thread) {
        thread = get_thread_by_id(channel->threads, cmd->args[0]);
    }
    if (!thread) {
        dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
        return;
    }
    list_all_comments(thread->comments, cli->socket_fd);
}

void handle_create_comment(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;
    channel_t *channel;
    thread_t *thread;
    comment_t *comment;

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
    channel = team->channels;
    if (!channel) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        return;
    }
    thread = get_thread_by_title(channel->threads, cmd->args[0]);
    if (!thread) {
        thread = get_thread_by_id(channel->threads, cmd->args[0]);
    }
    if (!thread) {
        dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
        return;
    }
    if (!comments_create(&thread->comments, cmd->args[1], cli->user_id)) {
        dprintf(cli->socket_fd, "%s Comment creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    comment = thread->comments;
    while (comment && comment->next)
        comment = comment->next;
    if (!comment) {
        dprintf(cli->socket_fd, "%s Comment creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_CREATED, comment->id,
        comment->content);
    server_event_reply_created(thread->id, cli->user_id, comment->content);
}
