/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** help.c
*/

#include "myftp.h"

void handle_help(client_t *client)
{
    send_resp(client->fd, "214 Help message.\r\n");
}
