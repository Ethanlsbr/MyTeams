/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** retr.c
*/

#include "myftp.h"

static void do_retr(int data_conn, int f)
{
    char b[1024];
    int r;

    while (TRUE) {
        r = read(f, b, 1024);
        if (r <= 0) {
            break;
        }
        write(data_conn, b, r);
    }
    close(f);
    close(data_conn);
    exit(NOERROR);
}

void handle_retr(client_t *client, char *arg)
{
    int data_conn = get_data_conn(client);
    int f;

    if (data_conn < 0) {
        send_resp(client->fd, "425 Use PASV or PORT first.\r\n");
        return;
    }
    f = open(arg, O_RDONLY);
    if (f < 0) {
        send_resp(client->fd, "550 File not found.\r\n");
        close(data_conn);
        return;
    }
    send_resp(client->fd, "150 File status okay.\r\n");
    if (fork() == 0) {
        do_retr(data_conn, f);
    }
    close(f);
    close(data_conn);
    send_resp(client->fd, "226 Closing data connection.\r\n");
}
