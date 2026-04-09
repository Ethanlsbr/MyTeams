/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** thread_utils.c
*/

#include "server.h"

thread_t *get_thread_by_title(thread_t *threads, const char *title)
{
    thread_t *curr = threads;

    while (curr) {
        if (strcasecmp(curr->title, title) == 0)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

thread_t *get_thread_by_id(thread_t *threads, const char *id)
{
    thread_t *curr = threads;

    while (curr) {
        if (strcasecmp(curr->id, id) == 0)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

bool list_all_threads(thread_t *threads, int sockfd)
{
    thread_t *curr = threads;

    while (curr) {
        dprintf(sockfd, "%s \"%s\" \"%s\" \"%ld\" \"%s\" \"%s\"\n",
            CODE_SUCCESS, curr->id, curr->author_id, curr->time,
            curr->title, curr->body);
        curr = curr->next;
    }
    return true;
}
