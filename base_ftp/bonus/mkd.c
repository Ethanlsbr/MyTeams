/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** mkd.c
*/

#include "myftp.h"
#include <sys/stat.h>

void handle_mkd(client_t *client, char *arg)
{
    if ((!arg) || (strlen(arg) == 0)) {
        send_resp(client->fd,
            "501 Syntax error in parameters or arguments.\r\n");
        return;
    }
    if (mkdir(arg, 0755) == 0) {
        send_resp(client->fd, "257 Directory created.\r\n");
    } else {
        send_resp(client->fd, "550 File unavailable.\r\n");
    }
}
