/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** pwd.c
*/

#include "myftp.h"

void handle_pwd(client_t *client)
{
    char resp[1024];

    snprintf(resp, sizeof(resp), "257 \"%s\"\r\n", client->cwd);
    send_resp(client->fd, resp);
}
