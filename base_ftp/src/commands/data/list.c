/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** list.c
*/

#include "myftp.h"

void handle_list(client_t *client, char *arg)
{
    int data_conn = get_data_conn(client);

    if (data_conn < 0) {
        send_resp(client->fd, "425 Use PASV or PORT first.\r\n");
        return;
    }
    send_resp(client->fd, "150 File status okay.\r\n");
    if (fork() == 0) {
        dup2(data_conn, STDOUT_FILENO);
        execlp("ls", "ls", "-l", arg, NULL);
        close(data_conn);
        exit(0);
    }
    close(data_conn);
    send_resp(client->fd, "226 Closing data connection.\r\n");
}
