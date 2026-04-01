/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_login.c
*/

#include "server.h"

bool find_user(user_t *users, const char *name)
{
    user_t *users_cpy = users;

    while (users_cpy != NULL) {
        if (strcasecmp(users_cpy->username, name) == 0) {
            users_cpy->online = true;
            server_event_user_logged_in(users_cpy->id);
            return true;
        }
        users_cpy = users_cpy->next;
    }
    return false;
}

user_t *add_user_node(const char *name)
{
    user_t *user = malloc(sizeof(user_t));
    uuid_t uuid;

    if (!user)
        return NULL;
    strcpy(user->username, name);
    uuid_generate(uuid);
    uuid_unparse(uuid, user->id);
    user->online = true;
    user->next = NULL;
    server_event_user_logged_in(user->id);
    return user;
}

bool create_user(user_t **users, const char *name)
{
    user_t *users_cpy = *users;

    if (strlen(name) > MAX_NAME_LENGTH)
        return false;
    if (users_cpy == NULL) {
        *users = add_user_node(name);
        return true;
    }
    while (users_cpy != NULL) {
        if (users_cpy->next == NULL) {
            users_cpy->next = add_user_node(name);
            return true;
        }
        users_cpy = users_cpy->next;
    }
    return false;
}

// Create and login a new user if not existing.
// Returns true if successfully created, false if user already exists
// or creation fails.
//
// users -> Whole users struct with &
// name -> Name of the user to login or create
bool user_login(user_t **users, const char *name)
{
    if ((!users) || (!name) || (name[0] == '\0'))
        return false;
    if (!find_user(*users, name)) {
        return create_user(users, name);
    }
    return false;
}
