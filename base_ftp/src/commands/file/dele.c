/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** dele.c
*/

#include "myftp.h"

void handle_dele(client_t *client, char *arg)
{
    if ((arg) && (remove(arg) == 0)) {
        send_resp(client->fd, "250 File deleted.\r\n");
    } else {
        send_resp(client->fd, "550 Delete failed.\r\n");
    }
}
