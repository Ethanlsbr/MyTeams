/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** command_router.c
*/

#include "router.h"
#include "protocol.h"

static const handler_map_t HANDLERS[] = {
    {CMD_HELP, &handle_help},
    {CMD_LOGIN, &handle_login},
    {CMD_LOGOUT, &handle_logout},
    {CMD_USERS, &handle_users},
    {NULL, NULL}
};

static void unknown_cmd(client_t *cli)
{
    char *err = "Unknown command\n";

    snprintf(cli->output_buffer, MAX_CMD_LEN, "%s", err);
    cli->output_len = strlen(cli->output_buffer);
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
