/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user
*/

#ifndef INCLUDED_USER_H
    #define INCLUDED_USER_H

    #include "server.h"

user_t *get_user_by_name(user_t *users, const char *name);
user_t *get_user_by_id(user_t *users, const char *id);
bool user_login(user_t **users, const char *name);
bool user_logout(user_t *users, const char *id);
bool list_all_user(user_t *users, int sockfd);
bool destroy_user(user_t *users, const char *name);
void destroy_all_user(user_t *users);

#endif
