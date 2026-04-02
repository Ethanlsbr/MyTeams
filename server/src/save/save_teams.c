/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** save_teams.c
*/

#include "persistence.h"

void save_teams(FILE *fp, team_t *teams)
{
    int count = 0;
    team_t *curr = teams;
    int empty_chan = 0;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = teams;
    while (curr) {
        fwrite(curr->name, sizeof(char), MAX_NAME_LENGTH, fp);
        fwrite(curr->id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(curr->desc, sizeof(char), MAX_DESCRIPTION_LENGTH, fp);
        save_subs(fp, curr->subs);
        fwrite(&empty_chan, sizeof(int), 1, fp);
        curr = curr->next;
    }
}
