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
    char uuid[UUID_STR_LEN];
    char user_name[MAX_NAME_LENGTH];
    int is_logged_in;
    struct user_s *next;
} user_t;

typedef struct sub_s {
    char user_uuid[UUID_STR_LEN];
    struct sub_s *next;
} sub_t;

typedef struct comment_s {
    char uuid[UUID_STR_LEN];
    char author_uuid[UUID_STR_LEN];
    time_t timestamp;
    char body[MAX_BODY_LENGTH];
    struct comment_s *next;
} comment_t;

typedef struct thread_s {
    char uuid[UUID_STR_LEN];
    char author_uuid[UUID_STR_LEN];
    time_t timestamp;
    char title[MAX_NAME_LENGTH];
    char body[MAX_BODY_LENGTH];
    struct comment_s *comments;
    struct thread_s *next;
} thread_t;

typedef struct channel_s {
    char uuid[UUID_STR_LEN];
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    struct thread_s *threads;
    struct channel_s *next;
} channel_t;

typedef struct team_s {
    char uuid[UUID_STR_LEN];
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    struct sub_s *subscribers;
    struct channel_s *channels;
    struct team_s *next;
} team_t;

typedef struct message_s {
    char sender_uuid[UUID_STR_LEN];
    char receiver_uuid[UUID_STR_LEN];
    time_t timestamp;
    char body[MAX_BODY_LENGTH];
    struct message_s *next;
} message_t;

typedef struct db_s {
    user_t *users;
    team_t *teams;
    message_t *private_messages;
} db_t;

#endif /* !TEAMS_DB_H_ */
