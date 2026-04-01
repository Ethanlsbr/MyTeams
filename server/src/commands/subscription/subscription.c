/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** subscription.c
*/

#include "server.h"

bool find_subs(sub_t *subs, const char *user_id)
{
    sub_t *subs_cpy = subs;

    while (subs_cpy != NULL) {
        if (strcasecmp(subs_cpy->user_id, user_id) == 0) {
            return false;
        }
        subs_cpy = subs_cpy->next;
    }
    return true;
}

sub_t *add_subs_node(const char *user_id)
{
    sub_t *new_subs = malloc(sizeof(sub_t));

    strcpy(new_subs->user_id, user_id);
    new_subs->next = NULL;
    return new_subs;
}

// Subscribe a specific user to a specific team.
// Return true if successfull, false otherwise.
//
// teams -> Whole teams struct
// user_id -> Id of the user
bool add_subscription(team_t *teams, const char *user_id)
{
    sub_t *subs_cpy;

    if ((!teams) || (!user_id) || (!find_subs(teams->subs, user_id))) {
        return false;
    }
    if (!teams->subs) {
        teams->subs = add_subs_node(user_id);
        return true;
    }
    subs_cpy = teams->subs;
    while (subs_cpy != NULL) {
        if (subs_cpy->next) {
            subs_cpy->next = add_subs_node(user_id);
            return true;
        }
        subs_cpy = subs_cpy->next;
    }
    return false;
}
