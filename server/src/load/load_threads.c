/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** load_threads.c
*/

#include "persistence.h"

static void load_comments(FILE *fp, thread_t *thread)
{
    int count = 0;
    comment_t *new_node = NULL;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(comment_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(comment_t));
        fread(new_node->id, sizeof(char), UUID_STR_LEN, fp);
        fread(new_node->author_id, sizeof(char), UUID_STR_LEN, fp);
        fread(&new_node->time, sizeof(time_t), 1, fp);
        fread(new_node->content, sizeof(char), MAX_BODY_LENGTH, fp);
        new_node->next = thread->comments;
        thread->comments = new_node;
    }
}

void load_threads(FILE *fp, channel_t *channel)
{
    int count = 0;
    thread_t *new_node = NULL;

    if (fread(&count, sizeof(int), 1, fp) != 1)
        return;
    for (int i = 0; i < count; i++) {
        new_node = malloc(sizeof(thread_t));
        if (!new_node)
            continue;
        memset(new_node, 0, sizeof(thread_t));
        fread(new_node->title, sizeof(char), MAX_NAME_LENGTH, fp);
        fread(new_node->id, sizeof(char), UUID_STR_LEN, fp);
        fread(new_node->author_id, sizeof(char), UUID_STR_LEN, fp);
        fread(&new_node->time, sizeof(time_t), 1, fp);
        fread(new_node->body, sizeof(char), MAX_BODY_LENGTH, fp);
        load_comments(fp, new_node);
        new_node->next = channel->threads;
        channel->threads = new_node;
    }
}
