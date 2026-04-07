/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** channels_info.c
*/

#include "server.h"

// Print all channels info of a specific team.
// Return false if teams is NULL, true otherwise.
//
// teams -> Specific teams struct
// sockfd -> File descriptor of the client
bool channels_info(team_t *teams, int sockfd)
{
    channel_t *channels_cpy;

    if (!teams)
        return false;
    channels_cpy = teams->channels;
    while (channels_cpy != NULL) {
        if (channels_cpy->desc[0] == '\0') {
            dprintf(sockfd, "Name: %s\nDesc: none\n", channels_cpy->name);
        } else {
            dprintf(sockfd, "Name: %s\nDesc: %s\n", channels_cpy->name,
                channels_cpy->desc);
        }
        channels_cpy = channels_cpy->next;
    }
    return true;
}
