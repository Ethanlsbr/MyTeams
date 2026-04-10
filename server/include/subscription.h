/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** subscription
*/

#ifndef INCLUDED_SUBSCRIPTION_H
    #define INCLUDED_SUBSCRIPTION_H

    #include "server.h"

bool add_subscription(team_t *teams, const char *id);
bool has_subscription(team_t *team, const char *user_id);
bool unsubscribe_user(team_t *teams, const char *user_id);
bool get_user_subs(team_t *teams, const char *user_id, int sockfd);
bool get_team_subscribers(team_t *team, user_t *users, int sockfd);
void destroy_subscription(sub_t *subs);

#endif
