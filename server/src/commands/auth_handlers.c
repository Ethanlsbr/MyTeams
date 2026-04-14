/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** auth_handlers.c
*/

#include "router.h"
#include "user.h"
#include "teams.h"
#include "thread.h"
#include "subscription.h"
#include "protocol_codes.h"

static void broadcast_login_to_clients(server_t *srv, client_t *author,
    user_t *user)
{
    client_t *curr = srv->clients;

    while (curr) {
        if (curr->logged && (curr != author) &&
            (strcasecmp(curr->user_id, user->id) != 0)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\"\n", CODE_AUTH_OK,
                user->id, user->username);
        }
        curr = curr->next;
    }
}

static void broadcast_logout_to_clients(server_t *srv, client_t *author,
    user_t *user)
{
    client_t *curr = srv->clients;

    while (curr) {
        if (curr->logged && (curr != author) &&
            (strcasecmp(curr->user_id, user->id) != 0)) {
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\"\n", CODE_LOGOUT,
                user->id, user->username);
        }
        curr = curr->next;
    }
}

static void process_login_response(server_t *srv, client_t *cli, user_t *user,
    bool user_created)
{
    cli->logged = true;
    strncpy(cli->user_id, user->id, UUID_STR_LEN - 1);
    cli->user_id[UUID_STR_LEN - 1] = '\0';
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_AUTH_OK,
        user->id, user->username);
    broadcast_login_to_clients(srv, cli, user);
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
    process_login_response(srv, cli, user, user_created);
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
    broadcast_logout_to_clients(srv, cli, user);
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

void handle_user(server_t *srv, client_t *cli, command_t *cmd)
{
    user_t *user = NULL;

    if (!cli->logged) {
        dprintf(cli->socket_fd, "%s Not logged in\n", CODE_FORBIDDEN);
        return;
    }
    if (cmd->arg_count != 1) {
        dprintf(cli->socket_fd, "%s Parameters error\n", CODE_BAD_PARAMS);
        return;
    }
    user = get_user_by_id(srv->data->users, cmd->args[0]);
    if (!user) {
        dprintf(cli->socket_fd, "%s User not found\n", CODE_NOT_FOUND);
        return;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%d\"\n", CODE_SUCCESS,
        user->id, user->username, user->online ? 1 : 0);
}

static channel_t *find_channel_by_id(channel_t *channels, const char *id)
{
    while (channels) {
        if (strcasecmp(channels->id, id) == 0)
            return channels;
        channels = channels->next;
    }
    return NULL;
}

static bool print_current_user_info(server_t *srv, client_t *cli)
{
    user_t *user = get_user_by_id(srv->data->users, cli->user_id);

    if (!user) {
        dprintf(cli->socket_fd, "%s User not found\n", CODE_NOT_FOUND);
        return false;
    }
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%d\"\n", CODE_INFO,
        user->id, user->username, user->online ? 1 : 0);
    return true;
}

static team_t *get_team_info_ctx(server_t *srv, client_t *cli)
{
    team_t *team = get_team_by_id(srv->data->teams, cli->team_ctx);

    if (!team) {
        dprintf(cli->socket_fd, "%s Team not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    if (!has_subscription(team, cli->user_id)) {
        dprintf(cli->socket_fd, "%s Not subscribed\n", CODE_FORBIDDEN);
        return NULL;
    }
    return team;
}

static channel_t *get_channel_info_ctx(client_t *cli, team_t *team)
{
    channel_t *channel = find_channel_by_id(team->channels, cli->chan_ctx);

    if (!channel) {
        dprintf(cli->socket_fd, "%s Channel not found\n", CODE_NOT_FOUND);
        return NULL;
    }
    return channel;
}

void handle_info(server_t *srv, client_t *cli, command_t *cmd)
{
    team_t *team = NULL;
    channel_t *channel = NULL;
    thread_t *thread = NULL;

    if (!cli->logged)
        return (void)dprintf(cli->socket_fd, "%s Not logged in\n",
            CODE_FORBIDDEN);
    if (cmd->arg_count != 0)
        return (void)dprintf(cli->socket_fd, "%s Parameters error\n",
            CODE_BAD_PARAMS);
    if (cli->team_ctx[0] == '\0')
        return (void)print_current_user_info(srv, cli);
    team = get_team_info_ctx(srv, cli);
    if (!team)
        return;
    if (cli->chan_ctx[0] == '\0')
        return (void)dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
            CODE_INFO, team->id, team->name, team->desc);
    channel = get_channel_info_ctx(cli, team);
    if (!channel)
        return;
    if (cli->thread_ctx[0] == '\0')
        return (void)dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%s\"\n",
            CODE_INFO, channel->id, channel->name, channel->desc);
    thread = get_thread_by_id(channel->threads, cli->thread_ctx);
    if (!thread)
        return (void)dprintf(cli->socket_fd, "%s Thread not found\n",
            CODE_NOT_FOUND);
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\" \"%ld\" \"%s\" \"%s\"\n",
        CODE_INFO, thread->id, thread->author_id, (long)thread->time,
        thread->title, thread->body);
}
