/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** thread
*/

#ifndef INCLUDED_THREAD_H
    #define INCLUDED_THREAD_H

    #include "teams_db.h"

thread_t *get_thread_by_title(thread_t *threads, const char *title);
thread_t *get_thread_by_id(thread_t *threads, const char *id);
comment_t *get_comment_by_id(comment_t *comments, const char *id);
bool list_all_threads(thread_t *threads, int sockfd);
bool list_all_comments(comment_t *comments, int sockfd);
bool threads_create(thread_t **threads, const char *title,
    const char *body, const char *author_id);
bool comments_create(comment_t **comments, const char *body,
    const char *author_id);
void destroy_all_threads(thread_t *threads);
void destroy_all_comments(comment_t *comments);

#endif
