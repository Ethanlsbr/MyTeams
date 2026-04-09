/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** save_threads.c
*/

#include "persistence.h"

static void save_comments(FILE *fp, comment_t *comments)
{
    int count = 0;
    comment_t *curr = comments;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = comments;
    while (curr) {
        fwrite(curr->id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(curr->author_id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(&curr->time, sizeof(time_t), 1, fp);
        fwrite(curr->content, sizeof(char), MAX_BODY_LENGTH, fp);
        curr = curr->next;
    }
}

void save_threads(FILE *fp, thread_t *threads)
{
    int count = 0;
    thread_t *curr = threads;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = threads;
    while (curr) {
        fwrite(curr->title, sizeof(char), MAX_NAME_LENGTH, fp);
        fwrite(curr->id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(curr->author_id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(&curr->time, sizeof(time_t), 1, fp);
        fwrite(curr->body, sizeof(char), MAX_BODY_LENGTH, fp);
        save_comments(fp, curr->comments);
        curr = curr->next;
    }
}
