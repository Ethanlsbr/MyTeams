/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** load_db.c
*/

#include "persistence.h"

int load_db(const char *path, db_t *db)
{
    FILE *fp = fopen(path, "rb");

    if ((!fp) || (!db))
        return -1;
    load_users(fp, db);
    load_teams(fp, db);
    load_messages(fp, db);
    fclose(fp);
    return 0;
}
