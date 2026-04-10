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
    {CMD_LIST, &handle_teams_list},
    {CMD_USE, &handle_use},
    {CMD_SUBSCRIBE, &handle_subscribe},
    {CMD_UNSUBSCRIBE, &handle_unsubscribe},
    {CMD_SUBSCRIBED, &handle_subscribed},
    {CMD_CHANNELS, &handle_channels_list},
    {CMD_CREATE_CHANNEL, &handle_channels_create},
    {CMD_INFO, &handle_info},
    {CMD_THREADS, &handle_threads},
    {CMD_CREATE_THREAD, &handle_create_thread},
    {CMD_COMMENTS, &handle_comments},
    {CMD_CREATE_COMMENT, &handle_create_comment},
    {NULL, NULL}
};

static void unknown_cmd(client_t *cli)
{
    char *err = "Unknown command\n";

    dprintf(cli->socket_fd, "%s %s", CODE_FORBIDDEN, err);
}

void route_command(server_t *srv, client_t *cli, command_t *cmd)
{
    for (int i = 0; HANDLERS[i].name; i++) {
        if (strcmp(cmd->name, HANDLERS[i].name) == 0) {
            HANDLERS[i].func(srv, cli, cmd);
            return;
        }
    }
    unknown_cmd(cli);
}
