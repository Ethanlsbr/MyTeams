/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** client_handler.c
*/

#include "myftp.h"

static void extract_and_shift(client_t *client, char *newline, char *line,
    int line_len)
{
    memcpy(line, client->buffer, line_len);
    line[line_len] = '\0';
    if (newline[0] == '\r') {
        memmove(client->buffer, newline + 2, client->buff_len - line_len - 1);
        client->buff_len -= (line_len + 2);
    } else {
        memmove(client->buffer, newline + 1, client->buff_len - line_len);
        client->buff_len -= (line_len + 1);
    }
}

static char *find_newline(char *buffer)
{
    char *newline = strstr(buffer, "\r\n");

    if (!newline) {
        newline = strchr(buffer, '\n');
    }
    return (newline);
}

static void process_lines(client_t *client)
{
    char *newl;
    char line[1024];
    char *cmd;

    while (true) {
        newl = find_newline(client->buffer);
        if (!newl) {
            break;
        }
        extract_and_shift(client, newl, line, newl - client->buffer);
        cmd = strtok(line, " \r\n");
        if (!cmd) {
            send_resp(client->fd, "500 Syntax error.\r\n");
            continue;
        }
        execute_command(client, cmd, strtok(NULL, "\r\n"));
    }
}

void handle_client(client_t *client)
{
    char buf[1024] = {0};
    ssize_t n = read(client->fd, buf, 1023);

    if (n <= 0) {
        handle_quit(client);
        return;
    }
    if (client->buff_len + n >= (int)sizeof(client->buffer) - 1) {
        client->buff_len = 0;
        memset(client->buffer, 0, sizeof(client->buffer));
    }
    memcpy(client->buffer + client->buff_len, buf, n);
    client->buff_len += n;
    client->buffer[client->buff_len] = '\0';
    process_lines(client);
}
