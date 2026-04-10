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

static channel_t *get_team_first_channel(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    if (!team->channels) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        return NULL;
    }
    return team->channels;
}

void handle_threads(server_t *srv, client_t *cli, command_t *cmd)
{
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
    channel = get_team_first_channel(srv, cli);
    if (!channel)
        return;
    list_all_threads(channel->threads, cli->socket_fd);
}

static bool create_and_send_thread(server_t *srv, client_t *cli,
    channel_t *channel, char *title, char *body)
{
    thread_t *thread;

    (void)srv;
    if (!threads_create(&channel->threads, title, body, cli->user_id)) {
        dprintf(cli->socket_fd, "%s Thread creation failed\n",
            CODE_SERVER_ERROR);
        return false;
    }
    thread = get_thread_by_title(channel->threads, title);
    if (!thread) {
        dprintf(cli->socket_fd, "%s Thread creation failed\n",
            CODE_SERVER_ERROR);
        return false;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n", CODE_CREATED,
        thread->id, thread->title, thread->body);
    server_event_thread_created(channel->id, thread->id, cli->user_id,
        title, body);
    return true;
}

void handle_create_thread(server_t *srv, client_t *cli, command_t *cmd)
{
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
    channel = get_team_first_channel(srv, cli);
    if (!channel)
        return;
    create_and_send_thread(srv, cli, channel, cmd->args[0], cmd->args[1]);
}
