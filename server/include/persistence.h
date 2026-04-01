/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** persistence.h
*/

#include "server.h"

#ifndef PERSISTENCE_H_
    #define PERSISTENCE_H_

    #define DB_PATH "myteams.db"

int save_db(const char *path, db_t *db);
int load_db(const char *path, db_t *db);

#endif /* !PERSISTENCE_H_ */
