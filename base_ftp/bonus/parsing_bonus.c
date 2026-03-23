/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** parsing.c
*/

#include "myftp.h"

static void handle_auth(client_t *client, char *cmd, char *arg)
{
    if (strcasecmp(cmd, "USER") == 0) {
        handle_user(client, arg);
        return;
    }
    if (strcasecmp(cmd, "PASS") == 0) {
        handle_pass(client, arg);
        return;
    }
    handle_quit(client);
}

static int is_auth(char *cmd)
{
    if (strcasecmp(cmd, "USER") == 0) {
        return (true);
    }
    if (strcasecmp(cmd, "PASS") == 0) {
        return (true);
    }
    if (strcasecmp(cmd, "QUIT") == 0) {
        return (true);
    }
    return (false);
}

static int handle_nav_commands(client_t *client, char *cmd, char *arg)
{
    if (strcasecmp(cmd, "PWD") == 0) {
        handle_pwd(client);
        return (true);
    }
    if (strcasecmp(cmd, "CWD") == 0) {
        handle_cwd(client, arg);
        return (true);
    }
    if (strcasecmp(cmd, "CDUP") == 0) {
        handle_cdup(client);
        return (true);
    }
    return (false);
}

static int handle_file_simple(client_t *client, char *cmd, char *arg)
{
    if (strcasecmp(cmd, "HELP") == 0) {
        handle_help(client);
        return (true);
    }
    if (strcasecmp(cmd, "NOOP") == 0) {
        handle_noop(client);
        return (true);
    }
    if (strcasecmp(cmd, "DELE") == 0) {
        handle_dele(client, arg);
        return (true);
    }
    return (false);
}

static int handle_bonus_commands(client_t *client, char *cmd, char *arg)
{
    if (strcasecmp(cmd, "MKD") == 0) {
        handle_mkd(client, arg);
        return (true);
    }
    if (strcasecmp(cmd, "RMD") == 0) {
        handle_rmd(client, arg);
        return (true);
    }
    return (false);
}

static int handle_data_gestion(client_t *client, char *cmd, char *arg)
{
    if (strcasecmp(cmd, "PASV") == 0) {
        handle_pasv(client);
        return (true);
    }
    if (strcasecmp(cmd, "PORT") == 0) {
        handle_port(client, arg);
        return (true);
    }
    return (false);
}

static int handle_data_transfer(client_t *client, char *cmd, char *arg)
{
    if (strcasecmp(cmd, "LIST") == 0) {
        handle_list(client, arg);
        return (true);
    }
    if (strcasecmp(cmd, "RETR") == 0) {
        handle_retr(client, arg);
        return (true);
    }
    if (strcasecmp(cmd, "STOR") == 0) {
        handle_stor(client, arg);
        return (true);
    }
    return (false);
}

static void handle_logged_commands(client_t *client, char *cmd, char *arg)
{
    if (handle_nav_commands(client, cmd, arg)) {
        return;
    }
    if (handle_file_simple(client, cmd, arg)) {
        return;
    }
    if (handle_data_gestion(client, cmd, arg)) {
        return;
    }
    if (handle_data_transfer(client, cmd, arg)) {
        return;
    }
    if (handle_bonus_commands(client, cmd, arg)) {
        return;
    }
    send_resp(client->fd, "500 Unknown command.\r\n");
}

static void execute_command(client_t *client, char *cmd, char *arg)
{
    if (is_auth(cmd)) {
        handle_auth(client, cmd, arg);
    } else if (!client->is_logged_in) {
        send_resp(client->fd, "530 Please login with USER and PASS.\r\n");
    } else {
        handle_logged_commands(client, cmd, arg);
    }
}

void handle_client(client_t *client)
{
    char buf[1024] = {0};
    ssize_t n = read(client->fd, buf, 1023);
    char *cmd;

    if (n <= 0) {
        handle_quit(client);
        return;
    }
    buf[n] = '\0';
    cmd = strtok(buf, " \r\n");
    if (!cmd) {
        send_resp(client->fd, "500 Syntax error, command unrecognized.\r\n");
        return;
    }
    execute_command(client, cmd, strtok(NULL, "\r\n"));
}
