/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** server.c
*/

#include "myftp.h"

static void init_clients(client_t *clients)
{
    int i;

    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i].fd = -1;
    }
}

static void fill_poll_fds(struct pollfd *fds, client_t *clients,
    int *nfds, int server_fd)
{
    int i;

    fds[0].fd = server_fd;
    fds[0].events = POLLIN;
    *nfds = 1;
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].fd != -1) {
            fds[*nfds].fd = clients[i].fd;
            fds[*nfds].events = POLLIN;
            (*nfds)++;
        }
    }
}

static void accept_new_client(int server_fd, client_t *clients, char *path)
{
    int i;
    int cfd;

    cfd = accept(server_fd, NULL, NULL);
    send_resp(cfd, "220 Service ready.\r\n");
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].fd == -1) {
            clients[i].fd = cfd;
            clients[i].is_logged_in = 0;
            clients[i].username = NULL;
            clients[i].cwd = strdup(path);
            clients[i].data_fd = -1;
            clients[i].data_addr.sin_family = AF_INET;
            clients[i].mode = 0;
            memset(clients[i].buffer, 0, sizeof(clients[i].buffer));
            clients[i].buff_len = 0;
            break;
        }
    }
}

static void handle_client_event(struct pollfd *pfd, client_t *clients)
{
    int j;

    if (!(pfd->revents & POLLIN))
        return;
    for (j = 0; j < MAX_CLIENTS; j++) {
        if (clients[j].fd == pfd->fd) {
            handle_client(&clients[j]);
            break;
        }
    }
}

static void handle_connected_clients(struct pollfd *fds,
    client_t *clients, int nfds)
{
    int i;

    for (i = 1; i < nfds; i++) {
        handle_client_event(&fds[i], clients);
    }
}

static void server_loop(int server_fd, client_t *clients, char *path)
{
    struct pollfd fds[MAX_CLIENTS + 1];
    int nfds;

    while (TRUE) {
        fill_poll_fds(fds, clients, &nfds, server_fd);
        if (poll(fds, nfds, -1) < 0)
            continue;
        if (fds[0].revents & POLLIN)
            accept_new_client(server_fd, clients, path);
        handle_connected_clients(fds, clients, nfds);
    }
}

int start_server(int port, char *path)
{
    int server_fd;
    client_t clients[MAX_CLIENTS];

    server_fd = create_server_socket(port);
    if (server_fd < 0) {
        perror("server_socket");
        return (ERROR);
    }
    init_clients(clients);
    signal(SIGCHLD, SIG_IGN);
    printf("MyFTP server started on port %d, path %s\n", port, path);
    server_loop(server_fd, clients, path);
    return (NOERROR);
}
