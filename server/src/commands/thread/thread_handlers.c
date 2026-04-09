/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** thread_handlers.c
*/

#include "router.h"
#include "teams.h"
#include "thread.h"
#include "protocol_codes.h"

void handle_threads(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;
    channel_t *channel;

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
    channel = team->channels;
    if (!channel) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        return;
    }
    list_all_threads(channel->threads, cli->socket_fd);
}

void handle_create_thread(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team;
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
    if (!threads_create(&channel->threads, cmd->args[0], cmd->args[1],
        cli->user_id)) {
        dprintf(cli->socket_fd, "%s Thread creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    thread = get_thread_by_title(channel->threads, cmd->args[0]);
    if (!thread) {
        dprintf(cli->socket_fd, "%s Thread creation failed\n",
            CODE_SERVER_ERROR);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
        CODE_CREATED, thread->id, thread->title, thread->body);
    server_event_thread_created(channel->id, thread->id, cli->user_id,
        thread->title, thread->body);
}
