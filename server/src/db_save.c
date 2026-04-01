/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** db_save.c
*/

#include "persistence.h"

static void save_users(FILE *fp, user_t *users)
{
    int count = 0;
    user_t *curr = users;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = users;
    while (curr) {
        fwrite(curr, sizeof(user_t) - sizeof(struct user_s *), 1, fp);
        curr = curr->next;
    }
}

static void save_teams(FILE *fp, team_t *teams)
{
    int count = 0;
    team_t *curr = teams;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
}

static void load_users(FILE *fp, db_t *db)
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

static void load_teams(FILE *fp, db_t *db)
{
    int count = 0;

    (void)db;
    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
}

int save_db(const char *path, db_t *db)
{
    FILE *fp = fopen(path, "wb");

    if ((!fp) || (!db))
        return -1;
    save_users(fp, db->users);
    save_teams(fp, db->teams);
    fclose(fp);
    return 0;
}

int load_db(const char *path, db_t *db)
{
    FILE *fp = fopen(path, "rb");

    if ((!fp) || (!db))
        return -1;
    load_users(fp, db);
    load_teams(fp, db);
    fclose(fp);
    return 0;
}
