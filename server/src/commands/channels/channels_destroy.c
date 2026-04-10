/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** channels_destroy.c
*/

#include "server.h"

// Destroy a specific channel of a specific team.
// Return True if successfull, false otherwise.
//
// teams -> Specific teams struct
// name -> Name of the channel to destroy
bool destroy_channel(team_t *teams, char *name)
{
    channel_t *channel_cpy;
    channel_t *prev;

    if ((!teams) || (!name))
        return false;
    channel_cpy = teams->channels;
    prev = teams->channels;
    while (channel_cpy != NULL) {
        if (strcasecmp(channel_cpy->name, name) == 0) {
            prev->next = channel_cpy->next;
            destroy_all_threads(channel_cpy->threads);
            free(channel_cpy);
            return true;
        }
        channel_cpy = channel_cpy->next;
    }
    return false;
}

// Destroy all channels of a specific team.
//
// channels -> Whole channels struct of a team
void destroy_all_channels(channel_t *channels)
{
    channel_t *tmp;

    while (channels != NULL) {
        tmp = channels->next;
        destroy_all_threads(channels->threads);
        free(channels);
        channels = tmp;
    }
}
