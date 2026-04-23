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
    channel = get_selected_channel(srv, cli);
    if (!channel)
        return;
    if (!channel->threads) {
        dprintf(cli->socket_fd, "%s No channels\n", CODE_NOT_FOUND);
        return;
    }
    list_all_threads(channel->threads, cli->socket_fd);
}
