/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** user.c
*/

#include "myftp.h"

void handle_user(client_t *client, char *arg)
{
    if (client->username) {
        free(client->username);
    }
    client->username = arg ? strdup(arg) : NULL;
    send_resp(client->fd, "331 User name okay, need password.\r\n");
}
