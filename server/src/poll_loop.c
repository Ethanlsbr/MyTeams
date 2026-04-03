/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** poll_loop.c
*/

#include "server.h"
#include "router.h"
#include <poll.h>

static void handle_new_connection(server_t *srv)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int fd = 0;

    fd = accept(srv->fd, (struct sockaddr *)&addr, &len);
    if (fd >= 0)
        add_client(srv, fd);
}

static int get_client_events(client_t *cli)
{
    if (cli->output_len > 0)
        return POLLIN | POLLOUT;
    return POLLIN;
}

static void fill_client_fds(server_t *srv, struct pollfd *fds)
{
    client_t *tmp = srv->clients;
    int i = 1;

    while (tmp) {
        if (!tmp->discard) {
            fds[i].fd = tmp->socket_fd;
            fds[i].events = get_client_events(tmp);
            fds[i].revents = 0;
            i++;
        }
        tmp = tmp->next;
    }
}

int build_pollfds(server_t *srv, struct pollfd **fds_out)
{
    int count = 1;
    struct pollfd *fds;

    count_clients(srv, &count);
    fds = malloc(sizeof(struct pollfd) * count);
    if (!fds)
        return 0;
    fds[0].fd = srv->fd;
    fds[0].events = POLLIN;
    fds[0].revents = 0;
    fill_client_fds(srv, fds);
    *fds_out = fds;
    return count;
}

static void handle_client_events(server_t *srv,
    client_t *curr, struct pollfd *pfd)
{
    if (pfd->revents & (POLLERR | POLLHUP)) {
        curr->discard = true;
        return;
    }
    if (pfd->revents & POLLIN)
        read_client(srv, curr);
    if (pfd->revents & POLLOUT)
        write_client(curr);
}

static void process_poll_events(server_t *srv, struct pollfd *fds, int nfds)
{
    client_t *curr = srv->clients;
    int i = 1;

    if (fds[0].revents & POLLIN)
        handle_new_connection(srv);
    while ((curr) && (i < nfds)) {
        if (!curr->discard) {
            handle_client_events(srv, curr, &fds[i]);
            i++;
        }
        curr = curr->next;
    }
    disconnect_clients(srv);
}

static int run_poll(server_t *srv, struct pollfd *fds, int nfds)
{
    if (poll(fds, nfds, -1) < 0) {
        free(fds);
        if (errno == EINTR)
            return 0;
        return -1;
    }
    process_poll_events(srv, fds, nfds);
    free(fds);
    return 0;
}

int execute_poll(server_t *srv)
{
    struct pollfd *fds = NULL;
    int nfds = 0;

    nfds = build_pollfds(srv, &fds);
    if ((nfds == 0) || (!fds))
        return -1;
    return run_poll(srv, fds, nfds);
}
