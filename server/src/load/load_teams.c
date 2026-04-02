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

    (void)db;
    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
}
