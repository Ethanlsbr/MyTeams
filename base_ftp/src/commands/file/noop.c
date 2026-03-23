/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** noop.c
*/

#include "myftp.h"

void handle_noop(client_t *client)
{
    send_resp(client->fd, "200 NOOP ok.\r\n");
}
