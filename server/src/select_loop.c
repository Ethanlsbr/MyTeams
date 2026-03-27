/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** select_loop.c
*/

#include "server.h"

static void set_fds(server_t *srv)
{
    client_t *tmp = srv->clients;

    FD_ZERO(&srv->read_fds);
    FD_ZERO(&srv->write_fds);
    FD_SET(srv->fd, &srv->read_fds);
    srv->max_fd = srv->fd;
    while (tmp) {
        if (!tmp->discard)
            FD_SET(tmp->socket_fd, &srv->read_fds);
        if (!tmp->discard && tmp->output_len > 0)
            FD_SET(tmp->socket_fd, &srv->write_fds);
        if (!tmp->discard && tmp->socket_fd > srv->max_fd)
            srv->max_fd = tmp->socket_fd;
        tmp = tmp->next;
    }
}

static void handle_new_connection(server_t *srv)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int fd = 0;

    if (FD_ISSET(srv->fd, &srv->read_fds)) {
        fd = accept(srv->fd, (struct sockaddr *)&addr, &len);
        if (fd >= 0) {
            add_client(srv, fd);
        }
    }
}

static void execute_parsed_command(client_t *cli, command_t *cmd)
{
    (void)cli;
    printf("Cmd: [%s], Args: %d\n", cmd->name, cmd->arg_count);
    for (int i = 0; i < cmd->arg_count; i++) {
        printf("  Arg[%d]: [%s]\n", i, cmd->args[i]);
    }
}

static void process_buffer(server_t *srv, client_t *cli)
{
    command_t cmd;

    (void)srv;
    if (parse_command(cli->input_buffer, &cmd) == 0) {
        execute_parsed_command(cli, &cmd);
        free_command(&cmd);
    } else {
        printf("Parsing error: [%s]\n", cli->input_buffer);
    }
    memset(cli->input_buffer, 0, sizeof(cli->input_buffer));
    cli->input_len = 0;
}

static void read_client(server_t *srv, client_t *cli)
{
    char c = 0;
    int ret = read(cli->socket_fd, &c, 1);

    if (ret <= 0) {
        cli->discard = true;
        return;
    }
    if (cli->input_len < MAX_CMD_LEN) {
        cli->input_buffer[cli->input_len] = c;
        cli->input_len++;
    }
    if ((c == '\n') || (cli->input_len == MAX_CMD_LEN)) {
        process_buffer(srv, cli);
    }
}

static void write_client(client_t *cli)
{
    int ret = write(cli->socket_fd, cli->output_buffer, cli->output_len);

    if (ret > 0) {
        memmove(cli->output_buffer, cli->output_buffer + ret,
            cli->output_len - ret);
        cli->output_len -= ret;
    } else if (ret < 0) {
        cli->discard = true;
    }
}

static void handle_clients(server_t *srv)
{
    client_t *curr = srv->clients;

    while (curr) {
        if ((!curr->discard) && (FD_ISSET(curr->socket_fd, &srv->read_fds)))
            read_client(srv, curr);
        if ((!curr->discard) && (curr->output_len > 0)
            && (FD_ISSET(curr->socket_fd, &srv->write_fds)))
            write_client(curr);
        curr = curr->next;
    }
    disconnect_clients(srv);
}

int execute_select(server_t *srv)
{
    set_fds(srv);
    if (select(srv->max_fd + 1, &srv->read_fds,
        &srv->write_fds, NULL, NULL) < 0) {
        if (errno == EINTR) {
            return 0;
        }
        return -1;
    }
    handle_new_connection(srv);
    handle_clients(srv);
    return 0;
}
