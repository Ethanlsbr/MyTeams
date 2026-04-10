/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** auth_handlers.c
*/

#include "router.h"
#include "user.h"
#include "protocol_codes.h"

static void process_login_response(client_t *cli, user_t *user,
    bool user_created)
{
    cli->logged = true;
    strncpy(cli->user_id, user->id, UUID_STR_LEN - 1);
    cli->user_id[UUID_STR_LEN - 1] = '\0';
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_AUTH_OK,
        user->id, user->username);
    if (user_created)
        server_event_user_created(user->id, user->username);
    server_event_user_logged_in(user->id);
}

void handle_login(server_t *srv, client_t *cli, command_t *cmd)
{
    user_t *user;
    bool user_created;

    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    user_created = (get_user_by_name(srv->data->users, cmd->args[0]) == NULL);
    if (!user_login(&srv->data->users, cmd->args[0])) {
        dprintf(cli->socket_fd, "%s Login failed\n", CODE_SERVER_ERROR);
        return;
    }
    user = get_user_by_name(srv->data->users, cmd->args[0]);
    if (!user) {
        dprintf(cli->socket_fd, "%s Login failed\n", CODE_SERVER_ERROR);
        return;
    }
    process_login_response(cli, user, user_created);
}

void handle_logout(server_t *srv, client_t *cli, command_t *cmd)
{
    user_t *user = NULL;
    
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    user = get_user_by_id(srv->data->users, cli->user_id);
    if ((!user) || (!user_logout(srv->data->users, cli->user_id))) {
        dprintf(cli->socket_fd, "%s Logout failed\n", CODE_SERVER_ERROR);
        return;
    }
    cli->logged = false;
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n",
        CODE_LOGOUT, user->id, user->username);
    server_event_user_logged_out(user->id);
    cli->user_id[0] = '\0';
}

void handle_users(server_t *srv, client_t *cli, command_t *cmd)
{
    (void)cmd;
    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    list_all_user(srv->data->users, cli->socket_fd);
}
