/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2 [WSL: Ubuntu]
** File description:
** comment_create.c
*/

#include "server.h"

comment_t *add_comment_node(const char *body, const char *author_id)
{
    comment_t *new_comment;
    uuid_t uuid;

    if ((!body) || (!author_id))
        return NULL;
    new_comment = malloc(sizeof(comment_t));
    if (!new_comment)
        return NULL;
    memset(new_comment, 0, sizeof(comment_t));
    strcpy(new_comment->author_id, author_id);
    strcpy(new_comment->content, body);
    uuid_generate(uuid);
    uuid_unparse(uuid, new_comment->id);
    new_comment->time = time(NULL);
    new_comment->next = NULL;
    return new_comment;
}

bool comments_create(comment_t **comments, const char *body,
    const char *author_id)
{
    comment_t *curr;
    comment_t *new_comment;

    if ((!comments) || (!body) || (!author_id))
        return false;
    new_comment = add_comment_node(body, author_id);
    if (!new_comment)
        return false;
    if (!*comments) {
        *comments = new_comment;
        return true;
    }
    curr = *comments;
    while (curr->next)
        curr = curr->next;
    curr->next = new_comment;
    return true;
}
