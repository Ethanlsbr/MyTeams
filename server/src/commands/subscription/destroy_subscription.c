/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** destroy_subscription.c
*/

#include "server.h"

// Destroy all subs from a team
//
// subs -> subscription struct of a specific team
void destroy_subscription(sub_t *subs)
{
    sub_t *tmp;

    while (subs != NULL) {
        tmp = subs->next;
        free(subs);
        subs = tmp;
    }
}
