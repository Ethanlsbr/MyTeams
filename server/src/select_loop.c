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
        if (!tmp->to_disconnect) {
            FD_SET(tmp->fd, &srv->read_fds);
            if (tmp->out_len > 0)
                FD_SET(tmp->fd, &srv->write_fds);
            if (tmp->fd > srv->max_fd)
                srv->max_fd = tmp->fd;
        }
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
        if (fd >= 0)
            add_client(srv, fd);
    }
}

static void read_client(server_t *srv, client_t *cli)
{
    char c = 0;
    int ret = read(cli->fd, &c, 1);

    (void)srv;
    if (ret <= 0) {
        cli->to_disconnect = TRUE;
        return;
    }
    if (cli->in_len < MAX_CMD_LEN) {
        cli->in_buf[cli->in_len] = c;
        cli->in_len++;
    }
    if ((c == '\n') || (cli->in_len == MAX_CMD_LEN)) {
        printf("Received: %s", cli->in_buf);
        memset(cli->in_buf, 0, sizeof(cli->in_buf));
        cli->in_len = 0;
    }
}

static void write_client(client_t *cli)
{
    int ret = write(cli->fd, cli->out_buf, cli->out_len);

    if (ret > 0) {
        memmove(cli->out_buf, cli->out_buf + ret,
            cli->out_len - ret);
        cli->out_len -= ret;
    } else if (ret < 0) {
        cli->to_disconnect = TRUE;
    }
}

static void handle_clients(server_t *srv)
{
    client_t *curr = srv->clients;

    while (curr) {
        if ((!curr->to_disconnect)
            && (FD_ISSET(curr->fd, &srv->read_fds)))
            read_client(srv, curr);
        if ((!curr->to_disconnect) && (curr->out_len > 0)
            && (FD_ISSET(curr->fd, &srv->write_fds)))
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
        if (errno == EINTR)
            return (0);
        return (-1);
    }
    handle_new_connection(srv);
    handle_clients(srv);
    return (NOERROR);
}
