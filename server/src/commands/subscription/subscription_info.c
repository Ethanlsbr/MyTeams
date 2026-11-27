/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** subscription_info.c
*/

#include "server.h"
#include "protocol_codes.h"
#include "user.h"

bool find_user_subs(sub_t *subs, const char *user_id)
{
    sub_t *subs_cpy = subs;

    while (subs_cpy != NULL) {
        if (strcasecmp(subs_cpy->user_id, user_id) == 0) {
            return true;
        }
        subs_cpy = subs_cpy->next;
    }
    return false;
}

// Print all teams subs of the user.
// Return false if args equal to NULL, true otherwise.
//
// teams -> Whole teams struct
// user_id -> Id of the user
// sockfd -> File descriptor of the client
bool get_user_subs(team_t *teams, const char *user_id, int sockfd)
{
    team_t *teams_cpy = teams;

    if ((!teams) || (!user_id))
        return false;
    while (teams_cpy != NULL) {
        if (find_user_subs(teams_cpy->subs, user_id)) {
            dprintf(sockfd, "%s \"%s\" \"%s\" \"%s\"\n",
                CODE_SUCCESS,
                teams_cpy->id,
                teams_cpy->name,
                teams_cpy->desc);
        }
        teams_cpy = teams_cpy->next;
    }
    return true;
}

bool get_team_subscribers(team_t *team, user_t *users, int sockfd)
{
    sub_t *subs_cpy;
    user_t *user;

    if (!team)
        return false;
    subs_cpy = team->subs;
    while (subs_cpy != NULL) {
        user = get_user_by_id(users, subs_cpy->user_id);
        if (user != NULL) {
            dprintf(sockfd, "%s \"%s\" \"%s\" \"%d\"\n",
                CODE_SUCCESS,
                user->id,
                user->username,
                user->online ? 1 : 0);
        }
        subs_cpy = subs_cpy->next;
    }
    return true;
}
