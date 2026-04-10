/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** subscription.c
*/

#include "server.h"

bool has_subscription(team_t *team, const char *user_id)
{
    sub_t *subs_cpy;

    if ((!team) || (!user_id))
        return false;
    subs_cpy = team->subs;
    while (subs_cpy != NULL) {
        if (strcasecmp(subs_cpy->user_id, user_id) == 0)
            return true;
        subs_cpy = subs_cpy->next;
    }
    return false;
}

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

    if (!new_subs)
        return NULL;
    strcpy(new_subs->user_id, user_id);
    new_subs->next = NULL;
    return new_subs;
}

// Subscribe a specific user to a specific team.
// Return true if successfull, false otherwise.
//
// teams -> Specific teams to subs the user
// user_id -> Id of the user
static void attach_sub_to_list(sub_t **subs, sub_t *new_subs)
{
    sub_t *subs_cpy = *subs;

    while (subs_cpy != NULL) {
        if (subs_cpy->next == NULL) {
            subs_cpy->next = new_subs;
            return;
        }
        subs_cpy = subs_cpy->next;
    }
}

bool add_subscription(team_t *teams, const char *user_id)
{
    sub_t *new_subs;

    if ((!teams) || (!user_id) || (!find_subs(teams->subs, user_id)))
        return false;
    if (!teams->subs) {
        teams->subs = add_subs_node(user_id);
        return teams->subs != NULL;
    }
    new_subs = add_subs_node(user_id);
    if (!new_subs)
        return false;
    attach_sub_to_list(&teams->subs, new_subs);
    return true;
}
