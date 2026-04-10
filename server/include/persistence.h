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

void save_users(FILE *fp, user_t *users);
void save_teams(FILE *fp, team_t *teams);
void save_subs(FILE *fp, sub_t *subs);
void save_channels(FILE *fp, channel_t *channels);
void save_threads(FILE *fp, thread_t *threads);
void save_messages(FILE *fp, message_t *messages);

void load_users(FILE *fp, db_t *db);
void load_teams(FILE *fp, db_t *db);
void load_subs(FILE *fp, team_t *team);
void load_channels(FILE *fp, team_t *team);
void load_threads(FILE *fp, channel_t *channel);
void load_messages(FILE *fp, db_t *db);

#endif /* !PERSISTENCE_H_ */
