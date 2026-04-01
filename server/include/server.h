/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** server.h
*/

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <uuid/uuid.h>
#include "../../myteams/logging_server.h"
#include "teams_db.h"
#include "user.h"
#include "parser.h"
#include "teams.h"
#include "subscription.h"

#ifndef SERVER_H_
    #define SERVER_H_

    #define MAX_CMD_LEN 512
    #define UUID_STR_LEN 37

typedef struct client_s {
    int socket_fd;
    char input_buffer[MAX_CMD_LEN + 1];
    int input_len;
    char output_buffer[MAX_CMD_LEN + 1];
    int output_len;
    bool logged;
    bool discard;
    char user_id[UUID_STR_LEN];
    char team_ctx[UUID_STR_LEN];
    char chan_ctx[UUID_STR_LEN];
    char thread_ctx[UUID_STR_LEN];
    struct client_s *next;
} client_t;

typedef struct server_s {
    int fd;
    int port;
    client_t *clients;
    db_t *data;
    fd_set read_fds;
    fd_set write_fds;
    int max_fd;
} server_t;

int server_init(server_t *srv, int port);
int server_run(server_t *srv);
void server_destroy(server_t *srv);

int execute_select(server_t *srv);

void add_client(server_t *srv, int fd);
void remove_client(server_t *srv, client_t *cli);
void disconnect_clients(server_t *srv);

#endif /* !SERVER_H_ */
