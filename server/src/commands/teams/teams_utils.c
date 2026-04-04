/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** teams_utils.c
*/

#include "server.h"
#include "protocol_codes.h"

team_t *get_team_by_name(team_t *teams, const char *name)
{
    team_t *teams_cpy = teams;

    while (teams_cpy != NULL) {
        if (strcasecmp(teams_cpy->name, name) == 0)
            return teams_cpy;
        teams_cpy = teams_cpy->next;
    }
    return NULL;
}

team_t *get_team_by_id(team_t *teams, const char *id)
{
    team_t *teams_cpy = teams;

    while (teams_cpy != NULL) {
        if (strcasecmp(teams_cpy->id, id) == 0)
            return teams_cpy;
        teams_cpy = teams_cpy->next;
    }
    return NULL;
}

bool list_all_teams(team_t *teams, int sockfd)
{
    team_t *teams_cpy = teams;

    if (!teams)
        return false;
    while (teams_cpy != NULL) {
        dprintf(sockfd, "%s \"%s\" \"%s\" \"%s\"\n",
            CODE_SUCCESS,
            teams_cpy->id,
            teams_cpy->name,
            teams_cpy->desc);
        teams_cpy = teams_cpy->next;
    }
    return true;
}
