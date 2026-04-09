/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** save_channels.c
*/

#include "persistence.h"

void save_channels(FILE *fp, channel_t *channels)
{
    int count = 0;
    channel_t *curr = channels;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = channels;
    while (curr) {
        fwrite(curr->name, sizeof(char), MAX_NAME_LENGTH, fp);
        fwrite(curr->id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(curr->desc, sizeof(char), MAX_DESCRIPTION_LENGTH, fp);
        save_threads(fp, curr->threads);
        curr = curr->next;
    }
}
