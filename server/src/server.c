/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** server.c
*/

#include "server.h"
#include "persistence.h"

static int setup_socket(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    struct sockaddr_in addr;

    if (fd < 0) {
        return -1;
    }
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        return -1;
    }
    if (listen(fd, 128) < 0) {
        return -1;
    }
    return fd;
}

int server_init(server_t *srv, int port)
{
    srv->port = port;
    srv->clients = NULL;
    srv->data = calloc(1, sizeof(db_t));
    if (!srv->data) {
        return -1;
    }
    load_db(DB_PATH, srv->data);
    srv->fd = setup_socket(port);
    if (srv->fd < 0) {
        return -1;
    }
    return 0;
}

void server_destroy(server_t *srv)
{
    client_t *tmp = srv->clients;
    client_t *next = NULL;

    if (srv->data) {
        save_db(DB_PATH, srv->data);
        free(srv->data);
    }
    if (srv->fd >= 0) {
        close(srv->fd);
    }
    while (tmp) {
        next = tmp->next;
        if (tmp->socket_fd >= 0) {
            close(tmp->socket_fd);
        }
        free(tmp);
        tmp = next;
    }
}

int server_run(server_t *srv)
{
    return execute_select(srv);
}
