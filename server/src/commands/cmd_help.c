/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** cmd_help.c
*/

#include "router.h"
#include "protocol_codes.h"

void handle_help(server_t *srv, client_t *cli, command_t *cmd)
{
    char *help = "Usage: /help /login /logout /users /user /send /messages "
        "/subscribe /subscribed /unsubscribe /use /create /list /info";

    (void)srv;
    (void)cmd;
    dprintf(cli->socket_fd, "%s \"%s\"\n", CODE_HELP, help);
}
