/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** channels
*/

#ifndef INCLUDED_CHANNELS_H
    #define INCLUDED_CHANNELS_H

    #include "server.h"

bool channels_create(team_t *teams, char *name, char *desc);
bool destroy_channel(team_t *teams, char *name);
void destroy_all_channels(channel_t *channels);
bool channels_info(team_t *teams, int sockfd);

#endif
