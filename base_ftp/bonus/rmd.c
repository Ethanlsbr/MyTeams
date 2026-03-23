/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** rmd.c
*/

#include "myftp.h"

void handle_rmd(client_t *client, char *arg)
{
    if ((!arg) || (strlen(arg) == 0)) {
        send_resp(client->fd,
            "501 Syntax error in parameters or arguments.\r\n");
        return;
    }
    if (rmdir(arg) == 0) {
        send_resp(client->fd, "250 Directory removed.\r\n");
    } else {
        send_resp(client->fd, "550 File unavailable.\r\n");
    }
}
