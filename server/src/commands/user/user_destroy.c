/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_destroy.c
*/

#include "server.h"

// Free a specific user.
// Returns true if free is successfull, false otherwise.
//
// users -> Whole users struct
// name -> Name of the user to Destroy
bool destroy_user(user_t *users, const char *name)
{
    user_t *users_cpy;
    user_t *prev;

    if ((!users) || (!name))
        return false;
    users_cpy = users;
    prev = users_cpy;
    while (users_cpy != NULL) {
        if (strcasecmp(users_cpy->username, name) == 0) {
            prev->next = users_cpy->next;
            free(users_cpy);
            return true;
        }
        prev = users_cpy;
        users_cpy = users_cpy->next;
    }
    return false;
}

// Free all user form server.
// Supposed to use at server shutdown.
//
// users -> Whole users struct
void destroy_all_user(user_t *users)
{
    user_t *tmp;

    while (users != NULL) {
        tmp = users->next;
        free(users);
        users = tmp;
    }
}
