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
    (void)path;
    (void)db;
    return 0;
}
