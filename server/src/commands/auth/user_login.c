/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_login.c
*/

#include "server.h"

user_t *get_user_by_name(user_t *users, const char *name)
{
    user_t *users_cpy = users;

    while (users_cpy != NULL) {
        if (strcasecmp(users_cpy->username, name) == 0) {
            return users_cpy;
        }
        users_cpy = users_cpy->next;
    }
    return NULL;
}

user_t *get_user_by_id(user_t *users, const char *id)
{
    user_t *users_cpy = users;

    while (users_cpy != NULL) {
        if (strcasecmp(users_cpy->id, id) == 0) {
            return users_cpy;
        }
        users_cpy = users_cpy->next;
    }
    return NULL;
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
    user_t *new_user;

    if (strlen(name) > MAX_NAME_LENGTH)
        return false;
    new_user = add_user_node(name);
    if (!new_user)
        return false;
    if (users_cpy == NULL) {
        *users = new_user;
        return true;
    }
    while (users_cpy != NULL) {
        if (users_cpy->next == NULL) {
            users_cpy->next = new_user;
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
    user_t *user;

    if ((!users) || (!name) || (name[0] == '\0'))
        return false;
    user = get_user_by_name(*users, name);
    if (user != NULL) {
        user->online = true;
        return true;
    }
    if (user == NULL) {
        return create_user(users, name);
    }
    return false;
}
