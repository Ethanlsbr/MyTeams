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
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include "teams_db.h"

#ifndef SERVER_H_
    #define SERVER_H_

    #define MAX_CMD_LEN 512
    #define UUID_STR_LEN 37
    #define TRUE true
    #define FALSE false
    #define ERROR 84
    #define NOERROR 0

typedef struct client_s {
    int fd;
    char in_buf[MAX_CMD_LEN + 1];
    int in_len;
    char out_buf[MAX_CMD_LEN + 1];
    int out_len;
    bool to_disconnect;
    bool is_logged_in;
    char user_uuid[UUID_STR_LEN];
    char context_team[UUID_STR_LEN];
    char context_channel[UUID_STR_LEN];
    char context_thread[UUID_STR_LEN];
    struct client_s *next;
} client_t;

typedef struct server_s {
    int fd;
    int port;
    client_t *clients;
    db_t *db;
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
