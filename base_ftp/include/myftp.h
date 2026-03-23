/*
** EPITECH PROJECT, 2025
** my_ftp
** File description:
** myftp.h
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <poll.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <fcntl.h>

#ifndef MYFTP_H_
    #define MYFTP_H_

    #define ERROR 84
    #define NOERROR 0
    #define MAX_CLIENTS 30
    #define TRUE 1
    #define FALSE 0

typedef struct client_s {
    int fd;
    char *cwd;
    int is_logged_in;
    char *username;
    int data_fd;
    int mode;
    struct sockaddr_in data_addr;
    char buffer[1024];
    int buff_len;
} client_t;

int start_server(int port, char *path);

void send_resp(int fd, const char *msg);
int create_server_socket(int port);
int create_data_socket(client_t *client);
int get_data_conn(client_t *client);

void handle_client(client_t *client);
void execute_command(client_t *client, char *cmd, char *arg);
void handle_user(client_t *client, char *arg);
void handle_pass(client_t *client, char *arg);
void handle_quit(client_t *client);
void handle_pwd(client_t *client);
void handle_cwd(client_t *client, char *arg);
void handle_cdup(client_t *client);
void handle_help(client_t *client);
void handle_noop(client_t *client);
void handle_dele(client_t *client, char *arg);
void handle_pasv(client_t *client);
void handle_port(client_t *client, char *arg);
void handle_list(client_t *client, char *arg);
void handle_retr(client_t *client, char *arg);
void handle_stor(client_t *client, char *arg);

#endif /* !MYFTP_H_ */
