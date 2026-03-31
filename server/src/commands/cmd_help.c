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
    char *help = "Usage:\n"
        "  /help, /login, /logout, /users, /user, /send, /messages\n"
        "  /subscribe, /subscribed, /unsubscribe, /use, /create\n"
        "  /list, /info\n";

    (void)srv;
    (void)cmd;
    cli->output_len = snprintf(cli->output_buffer, MAX_CMD_LEN,
        "%s Help content:\n%s", CODE_HELP, help);
}
