/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** cwd.c
*/

#include "myftp.h"

void handle_cwd(client_t *client, char *arg)
{
    if ((arg) && (chdir(arg) == 0)) {
        free(client->cwd);
        client->cwd = getcwd(NULL, 0);
        send_resp(client->fd, "250 Directory successfully changed.\r\n");
    } else {
        send_resp(client->fd, "550 Failed to change directory.\r\n");
    }
}
