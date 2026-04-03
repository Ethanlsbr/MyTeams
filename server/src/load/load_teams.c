/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** load_teams.c
*/

#include "persistence.h"

void load_teams(FILE *fp, db_t *db)
{
    int count = 0;
    team_t *new_node = NULL;
    int empty_chan = 0;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(team_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(team_t));
        fread(new_node->name, sizeof(char), MAX_NAME_LENGTH, fp);
        fread(new_node->id, sizeof(char), UUID_STR_LEN, fp);
        fread(new_node->desc, sizeof(char), MAX_DESCRIPTION_LENGTH, fp);
        load_subs(fp, new_node);
        fread(&empty_chan, sizeof(int), 1, fp);
        new_node->next = db->teams;
        db->teams = new_node;
    }
}
