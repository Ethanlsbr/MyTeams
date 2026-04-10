/*
** EPITECH PROJECT, 2026
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** comment
*/

#ifndef INCLUDED_COMMENT_H
    #define INCLUDED_COMMENT_H

    #include "teams_db.h"

comment_t *get_comment_by_id(comment_t *comments, const char *id);
bool list_all_comments(comment_t *comments, int sockfd);
bool comments_create(comment_t **comments, const char *body,
    const char *author_id);
void destroy_all_comments(comment_t *comments);

#endif
