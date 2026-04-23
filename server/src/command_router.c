/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** command_router.c
*/

#include "router.h"
#include "protocol.h"
#include "protocol_codes.h"

static const handler_map_t HANDLERS[] = {
    {CMD_HELP, &handle_help},
    {CMD_LOGIN, &handle_login},
    {CMD_LOGOUT, &handle_logout},
    {CMD_USERS, &handle_users},
    {CMD_USER, &handle_user},
    {CMD_SEND, &handle_send},
    {CMD_MESSAGES, &handle_messages},
    {CMD_CREATE, &handle_teams_create},
    {CMD_USE, &handle_use},
    {CMD_SUBSCRIBE, &handle_subscribe},
    {CMD_UNSUBSCRIBE, &handle_unsubscribe},
    {CMD_SUBSCRIBED, &handle_subscribed},
    {CMD_CHANNELS, &handle_channels_list},
    {CMD_INFO, &handle_info},
    {CMD_THREADS, &handle_threads},
    {CMD_COMMENTS, &handle_comments},
    {NULL, NULL}
};

static void handle_list_by_context(server_t *srv, client_t *cli,
    command_t *cmd)
{
    if (cli->team_ctx[0] == '\0') {
        handle_teams_list(srv, cli, cmd);
        return;
    }
    if (cli->chan_ctx[0] == '\0') {
        handle_channels_list(srv, cli, cmd);
        return;
    }
    if (cli->thread_ctx[0] == '\0') {
        handle_threads(srv, cli, cmd);
        return;
    }
    handle_comments(srv, cli, cmd);
}

static void unknown_cmd(client_t *cli)
{
    char *err = "Unknown command\n";

    dprintf(cli->socket_fd, "%s %s", CODE_FORBIDDEN, err);
}

void route_command(server_t *srv, client_t *cli, command_t *cmd)
{
    if (strcmp(cmd->name, CMD_LIST) == 0) {
        handle_list_by_context(srv, cli, cmd);
        return;
    }
    for (int i = 0; HANDLERS[i].name; i++) {
        if (strcmp(cmd->name, HANDLERS[i].name) == 0) {
            HANDLERS[i].func(srv, cli, cmd);
            return;
        }
    }
    unknown_cmd(cli);
}
