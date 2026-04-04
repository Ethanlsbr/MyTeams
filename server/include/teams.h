/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** teams
*/

#ifndef INCLUDED_TEAMS_H
    #define INCLUDED_TEAMS_H

    #include "server.h"

    team_t *get_team_by_name(team_t *teams, const char *name);
    team_t *get_team_by_id(team_t *teams, const char *id);
    bool list_all_teams(team_t *teams, int sockfd);
bool teams_create(team_t **teams, const char *name,
    const char *desc, const char *user_id);
void destroy_all_teams(team_t *teams);
bool destroy_team(team_t *teams, const char *name);

#endif
