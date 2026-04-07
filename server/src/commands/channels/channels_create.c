/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** channels_create.c
*/

#include "server.h"

bool find_channels(team_t *teams, char *name)
{
    channel_t *channel_cpy;

    if ((!teams) || (!teams->channels) || (!name))
        return false;
    channel_cpy = teams->channels;
    while (channel_cpy != NULL) {
        if (strcasecmp(channel_cpy->name, name) == 0) {
            return true;
        }
        channel_cpy = channel_cpy->next;
    }
    return false;
}

channel_t *add_channel_node(char *name, char *desc, char *teams_id)
{
    channel_t *new_channel = malloc(sizeof(channel_t));
    uuid_t uuid;

    if (!new_channel)
        return NULL;
    strcpy(new_channel->name, name);
    if (desc) {
        strcpy(new_channel->desc, desc);
    }
    uuid_generate(uuid);
    uuid_unparse(uuid, new_channel->id);
    new_channel->threads = NULL;
    new_channel->next = NULL;
    server_event_channel_created(teams_id, new_channel->id, new_channel->name);
    return new_channel;
}

// Create a channel with its name and description.
// Returns true if sucessfull, false otherwise.
//
// teams -> Specific teams struct
// name -> Name of the new channel
// desc -> Description of the new channel, can be NULL
bool channels_create(team_t *teams, char *name, char *desc)
{
    channel_t *channel_cpy;

    if ((!teams) || (!name))
        return false;
    if (!teams->channels) {
        teams->channels = add_channel_node(name, desc, teams->id);
        return teams->channels != NULL;
    }
    channel_cpy = teams->channels;
    while (channel_cpy != NULL) {
        if (channel_cpy->next == NULL) {
            channel_cpy->next = add_channel_node(name, desc, teams->id);
            return true;
        }
        channel_cpy = channel_cpy->next;
    }
    return false;
}
