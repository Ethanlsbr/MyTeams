/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** teams_db.h
*/

#include <time.h>

#ifndef TEAMS_DB_H_
    #define TEAMS_DB_H_

    #define MAX_NAME_LENGTH 32
    #define MAX_DESCRIPTION_LENGTH 255
    #define MAX_BODY_LENGTH 512
    #define UUID_STR_LEN 37

typedef struct user_s {
    char username[MAX_NAME_LENGTH];
    char id[UUID_STR_LEN];
    bool online;
    struct user_s *next;
} user_t;

typedef struct sub_s {
    struct sub_s *next;
    char user_id[UUID_STR_LEN];
} sub_t;

typedef struct comment_s {
    char id[UUID_STR_LEN];
    char author_id[UUID_STR_LEN];
    time_t time;
    char content[MAX_BODY_LENGTH];
    struct comment_s *next;
} comment_t;

typedef struct thread_s {
    char title[MAX_NAME_LENGTH];
    char id[UUID_STR_LEN];
    char author_id[UUID_STR_LEN];
    time_t time;
    char body[MAX_BODY_LENGTH];
    struct comment_s *comments;
    struct thread_s *next;
} thread_t;

typedef struct channel_s {
    char id[UUID_STR_LEN];
    char name[MAX_NAME_LENGTH];
    struct thread_s *threads;
    char desc[MAX_DESCRIPTION_LENGTH];
    struct channel_s *next;
} channel_t;

typedef struct team_s {
    char name[MAX_NAME_LENGTH];
    char id[UUID_STR_LEN];
    char desc[MAX_DESCRIPTION_LENGTH];
    struct sub_s *subs;
    struct channel_s *channels;
    struct team_s *next;
} team_t;

typedef struct message_s {
    char from_id[UUID_STR_LEN];
    char to_id[UUID_STR_LEN];
    time_t time;
    char message[MAX_BODY_LENGTH];
    struct message_s *next;
} message_t;

typedef struct db_s {
    user_t *users;
    team_t *teams;
    message_t *dms;
} db_t;

#endif /* !TEAMS_DB_H_ */
