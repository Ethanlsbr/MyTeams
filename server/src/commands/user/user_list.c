/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user_list.c
*/

#include "server.h"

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
