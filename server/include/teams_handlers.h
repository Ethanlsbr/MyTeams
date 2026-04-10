/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_handlers.h
*/

#ifndef TEAMS_HANDLERS_H
#define TEAMS_HANDLERS_H

#include "server.h"

bool validate_use_args(client_t *cli, command_t *cmd);
bool use_team_nav(server_t *srv, client_t *cli, char *arg);
bool use_channel_nav(server_t *srv, client_t *cli, char *arg);
bool use_thread_nav(server_t *srv, client_t *cli, char *arg);

#endif /* !TEAMS_HANDLERS_H */
