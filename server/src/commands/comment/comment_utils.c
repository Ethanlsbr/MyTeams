/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2 [WSL: Ubuntu]
** File description:
** comment_utils.c
*/

#include "server.h"

comment_t *get_comment_by_id(comment_t *comments, const char *id)
{
    comment_t *curr = comments;

    while (curr) {
        if (strcasecmp(curr->id, id) == 0)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

bool list_all_comments(comment_t *comments, int sockfd)
{
    comment_t *curr = comments;

    while (curr) {
        dprintf(sockfd, "%s \"%s\" \"%s\" \"%ld\" \"%s\"\n",
            CODE_SUCCESS, curr->id, curr->author_id, curr->time,
            curr->content);
        curr = curr->next;
    }
    return true;
}
