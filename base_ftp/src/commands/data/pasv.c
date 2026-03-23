/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** pasv.c
*/

#include "myftp.h"

void handle_pasv(client_t *client)
{
    struct sockaddr_in addr;
    socklen_t len;
    uint32_t ip;
    uint16_t port;
    char resp[1024];

    if (client->data_fd > 0) {
        close(client->data_fd);
    }
    client->data_fd = create_data_socket(client);
    client->mode = 1;
    len = sizeof(addr);
    getsockname(client->fd, (struct sockaddr *) &addr, &len);
    ip = ntohl(addr.sin_addr.s_addr);
    port = ntohs(client->data_addr.sin_port);
    snprintf(resp, sizeof(resp),
        "227 Entering Passive Mode (%d,%d,%d,%d,%d,%d)\r\n", (ip >> 24) & 0xFF,
        (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF, (port >> 8) & 0xFF,
        port & 0xFF);
    send_resp(client->fd, resp);
}
