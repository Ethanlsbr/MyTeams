/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_logout.c
*/

#include "server.h"

// Logout a user from the online state.
// Returns true if logout is successfull, false otherwise.
//
// users -> Whole users struct
// name -> Name of the user to logout
bool user_logout(user_t *users, const char *id)
{
    user_t *users_cpy;

    if ((!users) || (!id) || (id[0] == '\0'))
        return false;
    users_cpy = users;
    while (users_cpy != NULL) {
        if (strcasecmp(users_cpy->id, id) == 0) {
            users_cpy->online = false;
            return true;
        }
        users_cpy = users_cpy->next;
    }
    return false;
}
