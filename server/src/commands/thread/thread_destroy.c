/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2 [WSL: Ubuntu]
** File description:
** thread_destroy.c
*/

#include "server.h"

void destroy_all_threads(thread_t *threads)
{
    thread_t *next = NULL;

    while (threads) {
        next = threads->next;
        destroy_all_comments(threads->comments);
        free(threads);
        threads = next;
    }
}
