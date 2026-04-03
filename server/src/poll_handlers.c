/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** poll_handlers.c
*/

#include "server.h"
#include "router.h"

void count_clients(server_t *srv, int *count)
{
    client_t *tmp = srv->clients;

    while (tmp) {
        if (!tmp->discard)
            (*count)++;
        tmp = tmp->next;
    }
}

static void execute_parsed_command(server_t *srv,
    client_t *cli, command_t *cmd)
{
    route_command(srv, cli, cmd);
}

static void process_buffer(server_t *srv, client_t *cli)
{
    command_t cmd;

    if (parse_command(cli->input_buffer, &cmd) == 0) {
        execute_parsed_command(srv, cli, &cmd);
        free_command(&cmd);
    } else {
        printf("Parsing error: [%s]\n", cli->input_buffer);
    }
    memset(cli->input_buffer, 0, sizeof(cli->input_buffer));
    cli->input_len = 0;
}

void read_client(server_t *srv, client_t *cli)
{
    char c = 0;
    int ret = 0;

    ret = read(cli->socket_fd, &c, 1);
    if (ret <= 0) {
        cli->discard = true;
        return;
    }
    if (cli->input_len < MAX_CMD_LEN) {
        cli->input_buffer[cli->input_len] = c;
        cli->input_len++;
    }
    if ((c == '\n') || (cli->input_len == MAX_CMD_LEN))
        process_buffer(srv, cli);
}

void write_client(client_t *cli)
{
    int ret = 0;

    ret = write(cli->socket_fd, cli->output_buffer, cli->output_len);
    if (ret > 0) {
        memmove(cli->output_buffer, cli->output_buffer + ret,
            cli->output_len - ret);
        cli->output_len -= ret;
    } else if (ret < 0) {
        cli->discard = true;
    }
}
