/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** load_users.c
*/

#include "persistence.h"

void load_users(FILE *fp, db_t *db)
{
    int count = 0;
    user_t *new_node = NULL;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(user_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(user_t));
        if (fread(new_node, sizeof(user_t) - sizeof(struct user_s *),
            1, fp) != 1) {
            free(new_node);
            continue;
        }
        new_node->next = db->users;
        db->users = new_node;
        new_node->online = false;
        server_event_user_loaded(new_node->id, new_node->username);
    }
}
