/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** load_subs.c
*/

#include "persistence.h"

void load_subs(FILE *fp, team_t *team)
{
    int count = 0;
    sub_t *new_node = NULL;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(sub_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(sub_t));
        if (fread(new_node->user_id, sizeof(char),
            UUID_STR_LEN, fp) != UUID_STR_LEN) {
                free(new_node);
                continue;
        }
        new_node->next = team->subs;
        team->subs = new_node;
    }
}
