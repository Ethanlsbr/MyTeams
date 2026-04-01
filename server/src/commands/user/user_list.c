/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_list.c
*/

#include "server.h"

// List all user on the server.
// Returns false if user is NULL.
//
// users -> Whole users struct
// sockfd -> File descriptor of the client
bool list_all_user(user_t *users, int sockfd)
{
    user_t *users_cpy;

    if (!users)
        return false;
    users_cpy = users;
    while (users_cpy != NULL) {
        dprintf(sockfd, "%s\n", users_cpy->username);
        users_cpy = users_cpy->next;
    }
    return true;
}
