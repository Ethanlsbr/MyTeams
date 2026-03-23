/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** stor.c
*/

#include "myftp.h"

static void do_stor(int data_conn, int f)
{
    char b[1024];
    int r;

    while (TRUE) {
        r = read(data_conn, b, 1024);
        if (r <= 0) {
            break;
        }
        write(f, b, r);
    }
    close(f);
    close(data_conn);
    exit(NOERROR);
}

void handle_stor(client_t *client, char *arg)
{
    int data_conn = get_data_conn(client);
    int f;

    if (data_conn < 0) {
        send_resp(client->fd, "425 Use PASV or PORT first.\r\n");
        return;
    }
    f = open(arg, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (f < 0) {
        send_resp(client->fd, "550 Cannot create file.\r\n");
        close(data_conn);
        return;
    }
    send_resp(client->fd, "150 File status okay.\r\n");
    if (fork() == 0) {
        do_stor(data_conn, f);
    }
    close(f);
    close(data_conn);
    send_resp(client->fd, "226 Closing data connection.\r\n");
}
