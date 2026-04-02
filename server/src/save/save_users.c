/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** save_users.c
*/

#include "persistence.h"

void save_users(FILE *fp, user_t *users)
{
    int count = 0;
    user_t *curr = users;

    while (curr) {
        count++;
        curr = curr->next;
    }
    fwrite(&count, sizeof(int), 1, fp);
    curr = users;
    while (curr) {
        fwrite(curr, sizeof(user_t) - sizeof(struct user_s *), 1, fp);
        curr = curr->next;
    }
}
