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
    channel_t *channel;
    thread_t *thread;
    comment_t *comment;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if ((cli->team_ctx[0] != '\0') && (cli->chan_ctx[0] != '\0') && (cli->thread_ctx[0] != '\0')) {
        if (cmd->arg_count != 1) {
            dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
            return;
        }
        team = get_team_by_id(srv->data->teams, cli->team_ctx);
        if (!team) {
            dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
            return;
        }
        channel = team->channels;
        while (channel && strcasecmp(channel->id, cli->chan_ctx) != 0) {
            channel = channel->next;
        }
        if (!channel) {
            dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
            return;
        }
        thread = channel->threads;
        while (thread && strcasecmp(thread->id, cli->thread_ctx) != 0) {
            thread = thread->next;
        }
        if (!thread) {
            dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
            return;
        }
        if (!comments_create(&thread->comments, cmd->args[0], cli->user_id)) {
            dprintf(cli->socket_fd, "%s Comment creation failed\n", CODE_SERVER_ERROR);
            return;
        }
        comment = thread->comments;
        while (comment && comment->next) {
            comment = comment->next;
        }
        if (!comment) {
            dprintf(cli->socket_fd, "%s Comment creation failed\n", CODE_SERVER_ERROR);
            return;
        }
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n",
            CODE_CREATED, comment->id, comment->content);
        server_event_reply_created(thread->id, cli->user_id, comment->content);
        return;
    }
    if (cmd->arg_count != 2) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    if ((cli->team_ctx[0] != '\0') && (cli->chan_ctx[0] != '\0')) {
        team = get_team_by_id(srv->data->teams, cli->team_ctx);
        if (!team) {
            dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
            return;
        }
        channel = team->channels;
        while ((channel) && (strcasecmp(channel->id, cli->chan_ctx) != 0)) {
            channel = channel->next;
        }
        if (!channel) {
            dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
            return;
        }
        if (!threads_create(&channel->threads, cmd->args[0], cmd->args[1], cli->user_id)) {
            dprintf(cli->socket_fd, "%s Thread creation failed\n", CODE_SERVER_ERROR);
            return;
        }
        thread = get_thread_by_title(channel->threads, cmd->args[0]);
        if (!thread) {
            dprintf(cli->socket_fd, "%s Thread creation failed\n", CODE_SERVER_ERROR);
            return;
        }
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
            CODE_CREATED, thread->id, thread->title, thread->body);
        server_event_thread_created(channel->id, thread->id, cli->user_id,
            thread->title, thread->body);
        return;
    }
    if (cli->team_ctx[0] != '\0') {
        team = get_team_by_id(srv->data->teams, cli->team_ctx);
        if (!team) {
            dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
            return;
        }
        if (!channels_create(team, cmd->args[0], cmd->args[1])) {
            dprintf(cli->socket_fd, "%s Channel creation failed\n", CODE_SERVER_ERROR);
            return;
        }
        channel = team->channels;
        while (channel && strcasecmp(channel->name, cmd->args[0]) != 0) {
            channel = channel->next;
        }
        if (!channel) {
            dprintf(cli->socket_fd, "%s Channel creation failed\n", CODE_SERVER_ERROR);
            return;
        }
        dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
            CODE_CREATED, channel->id, channel->name, channel->desc);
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
    channel_t *channel;
    thread_t *thread;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cli->team_ctx[0] == '\0') {
        if (cmd->arg_count != 1) {
            dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
            return;
        }
    }
    else if (cli->chan_ctx[0] == '\0') {
        if ((cmd->arg_count < 1) || (cmd->arg_count > 2)) {
            dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
            return;
        }
    }
    else if (cli->thread_ctx[0] == '\0') {
        if ((cmd->arg_count < 1) || (cmd->arg_count > 3)) {
            dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
            return;
        }
    }
    else {
        if (cmd->arg_count != 0) {
            dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
            return;
        }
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
    if (cmd->arg_count >= 2) {
        channel = team->channels;
        while (channel) {
            if (strcasecmp(channel->name, cmd->args[1]) == 0 ||
                strcasecmp(channel->id, cmd->args[1]) == 0) {
                break;
            }
            channel = channel->next;
        }
        if (!channel) {
            dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
            return;
        }
        strncpy(cli->chan_ctx, channel->id, UUID_STR_LEN - 1);
        cli->chan_ctx[UUID_STR_LEN - 1] = '\0';
    }
    if (cmd->arg_count >= 3) {
        if ((!channel) || (cli->chan_ctx[0] == '\0')) {
            dprintf(cli->socket_fd, "%s No channel context\n", CODE_FORBIDDEN);
            return;
        }
        thread = channel->threads;
        while (thread) {
            if ((strcasecmp(thread->title, cmd->args[2]) == 0) ||
                (strcasecmp(thread->id, cmd->args[2]) == 0)) {
                break;
            }
            thread = thread->next;
        }
        if (!thread) {
            dprintf(cli->socket_fd, "%s Thread not found\n", CODE_NOT_FOUND);
            return;
        }
        strncpy(cli->thread_ctx, thread->id, UUID_STR_LEN - 1);
        cli->thread_ctx[UUID_STR_LEN - 1] = '\0';
    }
    dprintf(cli->socket_fd, "%s \"%s\"\n", CODE_USE, team->id);
}
