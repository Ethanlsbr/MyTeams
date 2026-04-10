/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** load_messages.c
*/

#include "persistence.h"

void load_messages(FILE *fp, db_t *db)
{
    int count = 0;
    message_t *new_node = NULL;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(message_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(message_t));
        fread(new_node->from_id, sizeof(char), UUID_STR_LEN, fp);
        fread(new_node->to_id, sizeof(char), UUID_STR_LEN, fp);
        fread(&new_node->time, sizeof(time_t), 1, fp);
        fread(new_node->message, sizeof(char), MAX_BODY_LENGTH, fp);
        new_node->next = db->dms;
        db->dms = new_node;
    }
}
