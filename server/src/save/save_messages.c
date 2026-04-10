/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** save_messages.c
*/

#include "persistence.h"

void save_messages(FILE *fp, message_t *messages)
{
    int count = 0;
    message_t *curr = messages;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = messages;
    while (curr) {
        fwrite(curr->from_id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(curr->to_id, sizeof(char), UUID_STR_LEN, fp);
        fwrite(&curr->time, sizeof(time_t), 1, fp);
        fwrite(curr->message, sizeof(char), MAX_BODY_LENGTH, fp);
        curr = curr->next;
    }
}
