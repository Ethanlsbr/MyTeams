/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** load_channels.c
*/

#include "persistence.h"

void load_channels(FILE *fp, team_t *team)
{
    int count = 0;
    channel_t *new_node = NULL;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(channel_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(channel_t));
        fread(new_node->name, sizeof(char), MAX_NAME_LENGTH, fp);
        fread(new_node->id, sizeof(char), UUID_STR_LEN, fp);
        fread(new_node->desc, sizeof(char), MAX_DESCRIPTION_LENGTH, fp);
        load_threads(fp, new_node);
        new_node->next = team->channels;
        team->channels = new_node;
    }
}
