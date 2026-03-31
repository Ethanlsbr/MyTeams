/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** cmd_help.c
*/

#include "router.h"
#include "protocol.h"
#include "protocol_codes.h"

void handle_help(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)srv;
    (void)cmd;
    char *help = "Usage:\n"
                  "  /help, /login, /logout, /users, /user, /send, /messages\n"
                  "  /subscribe, /subscribed, /unsubscribe, /use, /create\n"
                  "  /list, /info\n";

    dprintf(cli->socket_fd, "%s Help content:\n%s", CODE_HELP, help);
}
