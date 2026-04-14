/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** client_manager.c
*/

#include "server.h"

static void broadcast_disconnect_logout(server_t *srv, client_t *leaving,
    user_t *user)
{
    client_t *curr = srv->clients;

    while (curr) {
        if (curr->logged && (curr != leaving) &&
            (strcasecmp(curr->user_id, user->id) != 0)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\"\n", CODE_LOGOUT,
                user->id, user->username);
        }
        curr = curr->next;
    }
}

void add_client(server_t *srv, int fd)
{
    client_t *new_cli = malloc(sizeof(client_t));

    if (!new_cli)
        return;
    memset(new_cli, 0, sizeof(client_t));
    new_cli->socket_fd = fd;
    new_cli->next = srv->clients;
    srv->clients = new_cli;
}

void remove_client(server_t *srv, client_t *cli)
{
    client_t *curr = srv->clients;
    client_t *prev = NULL;

    while (curr) {
        if ((curr == cli) && (prev)) {
            prev->next = curr->next;
            free(curr);
            return;
        }
        if (curr == cli) {
            srv->clients = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void disconnect_clients(server_t *srv)
{
    client_t *curr = srv->clients;
    client_t *next = NULL;
    user_t *user = NULL;

    while (curr) {
        next = curr->next;
        if ((curr->discard) && (curr->output_len == 0) && (curr->logged)) {
            user = get_user_by_id(srv->data->users, curr->user_id);
            if (user)
                broadcast_disconnect_logout(srv, curr, user);
            user_logout(srv->data->users, curr->user_id);
            server_event_user_logged_out(curr->user_id);
            curr->logged = false;
            curr->user_id[0] = '\0';
        }
        if ((curr->discard) && (curr->output_len == 0)
            && (curr->socket_fd >= 0)) {
            close(curr->socket_fd);
        }
        if ((curr->discard) && (curr->output_len == 0)) {
            remove_client(srv, curr);
        }
        curr = next;
    }
}
