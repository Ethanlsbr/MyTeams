/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** quit.c
*/

#include "myftp.h"

void handle_quit(client_t *client)
{
    send_resp(client->fd, "221 Service closing control connection.\r\n");
    if (client->username) {
        free(client->username);
    }
    if (client->cwd) {
        free(client->cwd);
    }
    if (client->data_fd > 0) {
        close(client->data_fd);
    }
    close(client->fd);
    client->fd = -1;
}
