#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <string.h>
#include <unistd.h>

#include "parser.h"
#include "protocol_codes.h"
#include "server.h"

void handle_help(server_t *srv, client_t *cli, command_t *cmd);

static int read_all_from_fd(int fd, char *buf, size_t size)
{
    ssize_t total = 0;
    ssize_t n = 0;

    while ((size_t)total < size - 1) {
        n = read(fd, buf + total, size - 1 - (size_t)total);
        if (n <= 0)
            break;
        total += n;
    }
    buf[total] = '\0';
    return (int)total;
}

Test(cmd_help, prints_help_code_and_usage)
{
    int pipefd[2];
    char out[1024] = {0};
    client_t cli = {0};
    server_t srv = {0};
    command_t cmd = {0};

    cr_assert_eq(pipe(pipefd), 0);
    cli.socket_fd = pipefd[1];

    handle_help(&srv, &cli, &cmd);
    close(pipefd[1]);

    read_all_from_fd(pipefd[0], out, sizeof(out));
    close(pipefd[0]);

    cr_assert(strncmp(out, CODE_HELP, strlen(CODE_HELP)) == 0);
    cr_assert(strstr(out, "Usage: /help /login /logout") != NULL);
}
