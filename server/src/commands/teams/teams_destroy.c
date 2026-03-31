/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** teams_destroy.c
*/

#include "server.h"

bool destroy_team(team_t *teams, const char *name)
{
    team_t *teams_cpy;
    team_t *prev;

    if ((!teams) || (!name))
        return false;
    teams_cpy = teams;
    prev = teams_cpy;
    while (teams_cpy != NULL) {
        if (strcasecmp(teams_cpy->name, name) == 0) {
            prev->next = teams_cpy->next;
            //to do
            //destroy_subscribtion(teams->subs);
            //destroy_channels(teams->channels);
            free(teams_cpy);
            return true;
        }
        prev = teams_cpy;
        teams_cpy = teams_cpy->next;
    }
    return false;
}

void destroy_all_teams(team_t *teams)
{
    team_t *tmp;

    while (teams != NULL) {
        tmp = teams->next;
        //to do
        //destroy_subscribtion(teams->subs);
        //destroy_channels(teams->channels);
        free(teams);
        teams = tmp;
    }
}
