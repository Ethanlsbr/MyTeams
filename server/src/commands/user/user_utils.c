/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_utils.c
*/

#include "server.h"

// Give the corresponding id of a specific user.
// Returns a new malloced char or NULL if not found.
//
// users -> Whole users struct
// name -> Name of the user
char *get_user_id(user_t *users, char *name)
{
    user_t *users_cpy = users;

    if ((!users) || (!name))
        return NULL;
    while (users_cpy != NULL) {
        if (strcasecmp(users_cpy->username, name) == 0) {
            return strdup(users_cpy->id);
        }
    }
    return NULL;
}
