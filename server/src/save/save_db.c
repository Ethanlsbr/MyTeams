/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** save_db.c
*/

#include "persistence.h"

int save_db(const char *path, db_t *db)
{
    FILE *fp = fopen(path, "wb");

    if ((!fp) || (!db))
        return -1;
    save_users(fp, db->users);
    save_teams(fp, db->teams);
    save_messages(fp, db->dms);
    fclose(fp);
    return 0;
}
