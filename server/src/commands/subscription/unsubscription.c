/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** unsubscription.c
*/

#include "server.h"

static void remove_subscription_node(team_t *teams, sub_t *node, sub_t *prev)
{
    if (node == teams->subs)
        teams->subs = node->next;
    else
        prev->next = node->next;
    free(node);
}

// Unsubscribe a specific user.
// Returns true if successfull, false otherwise.
//
// teams -> Specific team to unsubscribe the user from
// user_id -> Id of the user to unsubscribe
bool unsubscribe_user(team_t *teams, const char *user_id)
{
    sub_t *subs_cpy;
    sub_t *prev;

    if ((!teams) || (!user_id))
        return false;
    subs_cpy = teams->subs;
    prev = teams->subs;
    while (subs_cpy != NULL) {
        if (strcasecmp(subs_cpy->user_id, user_id) == 0) {
            remove_subscription_node(teams, subs_cpy, prev);
            return true;
        }
        prev = subs_cpy;
        subs_cpy = subs_cpy->next;
    }
    return false;
}
