/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** pass.c
*/

#include "myftp.h"

void handle_pass(client_t *client, char *arg)
{
    (void)arg;
    if ((client->username) && (strcmp(client->username, "Anonymous") == 0)) {
        client->is_logged_in = 1;
        send_resp(client->fd, "230 User logged in, proceed.\r\n");
    } else {
        send_resp(client->fd, "530 Login incorrect.\r\n");
    }
}
