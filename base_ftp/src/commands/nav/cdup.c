/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** cdup.c
*/

#include "myftp.h"

void handle_cdup(client_t *client)
{
    if (chdir("..") == 0) {
        free(client->cwd);
        client->cwd = getcwd(NULL, 0);
        send_resp(client->fd, "200 Directory successfully changed.\r\n");
    } else {
        send_resp(client->fd, "550 Failed to change directory.\r\n");
    }
}
