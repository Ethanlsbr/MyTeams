/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** port.c
*/

#include "myftp.h"

void handle_port(client_t *client, char *arg)
{
    int h1;
    int h2;
    int h3;
    int h4;
    int p1;
    int p2;
    char ip[64];

    if ((arg)
        && (sscanf(arg, "%d,%d,%d,%d,%d,%d", &h1, &h2, &h3, &h4, &p1, &p2)
            == 6)) {
        snprintf(ip, sizeof(ip), "%d.%d.%d.%d", h1, h2, h3, h4);
        client->data_addr.sin_family = AF_INET;
        client->data_addr.sin_port = htons(p1 * 256 + p2);
        inet_pton(AF_INET, ip, &client->data_addr.sin_addr);
        client->mode = 2;
        send_resp(client->fd, "200 PORT command successful.\r\n");
    } else
        send_resp(client->fd,
            "501 Syntax error in parameters or arguments.\r\n");
}
