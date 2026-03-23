/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** socket_utils.c
*/

#include "myftp.h"

void send_resp(int fd, const char *msg)
{
    write(fd, msg, strlen(msg));
}

int create_server_socket(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    struct sockaddr_in addr;

    if (fd < 0) {
        return (-1);
    }
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(fd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        close(fd);
        return (-1);
    }
    if (listen(fd, 3) < 0) {
        close(fd);
        return (-1);
    }
    return (fd);
}

int create_data_socket(client_t *client)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    struct sockaddr_in addr;
    socklen_t len;

    if (fd < 0) {
        return -1;
    }
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = 0;
    bind(fd, (struct sockaddr *) &addr, sizeof(addr));
    listen(fd, 1);
    len = sizeof(addr);
    getsockname(fd, (struct sockaddr *) &addr, &len);
    client->data_addr = addr;
    return fd;
}

static int connect_active_mode(client_t *client)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (connect(fd, (struct sockaddr *)&client->data_addr,
            sizeof(client->data_addr)) < 0) {
        close(fd);
        return (-1);
    }
    client->mode = 0;
    return (fd);
}

int get_data_conn(client_t *client)
{
    socklen_t len = sizeof(struct sockaddr_in);
    int fd;

    if (client->mode == 1) {
        fd = accept(client->data_fd, NULL, &len);
        close(client->data_fd);
        client->data_fd = -1;
        client->mode = 0;
        return (fd);
    }
    if (client->mode == 2)
        return (connect_active_mode(client));
    return (-1);
}
