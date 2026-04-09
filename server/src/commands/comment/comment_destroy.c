/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2 [WSL: Ubuntu]
** File description:
** comment_destroy.c
*/

#include "server.h"

void destroy_all_comments(comment_t *comments)
{
    comment_t *next = NULL;

    while (comments) {
        next = comments->next;
        free(comments);
        comments = next;
    }
}
