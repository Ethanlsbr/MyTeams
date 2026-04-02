/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** save_subs.c
*/

#include "persistence.h"

void save_subs(FILE *fp, sub_t *subs)
{
    int count = 0;
    sub_t *curr = subs;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = subs;
    while (curr) {
        fwrite(curr->user_id, sizeof(char), UUID_STR_LEN, fp);
        curr = curr->next;
    }
}
