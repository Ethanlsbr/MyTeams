/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** user
*/

#ifndef INCLUDED_USER_H
    #define INCLUDED_USER_H

#include "server.h"

void user_login(user_t **users, const char *name);
void user_logout(user_t *users, char *name);
void list_all_user(user_t *users, int sockfd);

#endif
