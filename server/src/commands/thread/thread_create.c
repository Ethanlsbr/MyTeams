/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2 [WSL: Ubuntu]
** File description:
** thread_create.c
*/

#include "server.h"

thread_t *add_thread_node(const char *title, const char *body,
    const char *author_id)
{
    thread_t *new_thread;
    uuid_t uuid;

    if ((!title) || (!body) || (!author_id))
        return NULL;
    new_thread = malloc(sizeof(thread_t));
    if (!new_thread)
        return NULL;
    memset(new_thread, 0, sizeof(thread_t));
    strcpy(new_thread->title, title);
    strcpy(new_thread->body, body);
    strcpy(new_thread->author_id, author_id);
    uuid_generate(uuid);
    uuid_unparse(uuid, new_thread->id);
    new_thread->time = time(NULL);
    new_thread->comments = NULL;
    new_thread->next = NULL;
    return new_thread;
}

static void attach_thread_to_list(thread_t **threads, thread_t *new_thread)
{
    thread_t *curr;

    if (!*threads) {
        *threads = new_thread;
        return;
    }
    curr = *threads;
    while (curr->next)
        curr = curr->next;
    curr->next = new_thread;
}

bool threads_create(thread_t **threads, const char *title,
    const char *body, const char *author_id)
{
    thread_t *curr;
    thread_t *new_thread;

    if ((!threads) || (!title) || (!body) || (!author_id))
        return false;
    curr = *threads;
    while (curr) {
        if (strcasecmp(curr->title, title) == 0)
            return false;
        curr = curr->next;
    }
    new_thread = add_thread_node(title, body, author_id);
    if (!new_thread)
        return false;
    attach_thread_to_list(threads, new_thread);
    return true;
}
