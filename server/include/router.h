/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** router.h
*/

#include "server.h"

#ifndef ROUTER_H_
    #define ROUTER_H_

typedef void (*handler_t)(server_t *srv, client_t *cli, command_t *cmd);

typedef struct handler_map_s {
    char *name;
    handler_t func;
} handler_map_t;

void route_command(server_t *srv, client_t *cli, command_t *cmd);

void handle_help(server_t *srv, client_t *cli, command_t *cmd);
void handle_login(server_t *srv, client_t *cli, command_t *cmd);
void handle_logout(server_t *srv, client_t *cli, command_t *cmd);
void handle_users(server_t *srv, client_t *cli, command_t *cmd);
void handle_user(server_t *srv, client_t *cli, command_t *cmd);
void handle_info(server_t *srv, client_t *cli, command_t *cmd);
void handle_send(server_t *srv, client_t *cli, command_t *cmd);
void handle_messages(server_t *srv, client_t *cli, command_t *cmd);
void handle_teams_create(server_t *srv, client_t *cli, command_t *cmd);
void handle_teams_list(server_t *srv, client_t *cli, command_t *cmd);
void handle_use(server_t *srv, client_t *cli, command_t *cmd);
void handle_subscribe(server_t *srv, client_t *cli, command_t *cmd);
void handle_unsubscribe(server_t *srv, client_t *cli, command_t *cmd);
void handle_subscribed(server_t *srv, client_t *cli, command_t *cmd);
void handle_channels_list(server_t *srv, client_t *cli, command_t *cmd);
void handle_channels_create(server_t *srv, client_t *cli, command_t *cmd);
void handle_channels_info(server_t *srv, client_t *cli, command_t *cmd);
void handle_threads(server_t *srv, client_t *cli, command_t *cmd);
void handle_create_thread(server_t *srv, client_t *cli, command_t *cmd);
void handle_comments(server_t *srv, client_t *cli, command_t *cmd);
void handle_create_comment(server_t *srv, client_t *cli, command_t *cmd);

#endif /* !ROUTER_H_ */
