/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user
*/

#ifndef INCLUDED_USER_H
    #define INCLUDED_USER_H

    #include "server.h"

bool user_login(user_t **users, const char *name);
bool user_logout(user_t *users, char *name);
bool list_all_user(user_t *users, int sockfd);
bool destroy_user(user_t *users, const char *name);
void destroy_all_user(user_t *users);

#endif
