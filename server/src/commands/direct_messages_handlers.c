/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** direct_messages_handlers.c
*/

#include "router.h"
#include "user.h"
#include "protocol_codes.h"

static bool is_conversation_match(message_t *msg,
    const char *first_id, const char *second_id)
{
    if (!msg)
        return false;
    return ((strcasecmp(msg->from_id, first_id) == 0 &&
        strcasecmp(msg->to_id, second_id) == 0) ||
        (strcasecmp(msg->from_id, second_id) == 0 &&
        strcasecmp(msg->to_id, first_id) == 0));
}

static bool append_private_message(db_t *db,
    const char *sender_id, const char *receiver_id, const char *body)
{
    message_t *new_msg = NULL;
    message_t *curr = NULL;

    if ((!db) || (!sender_id) || (!receiver_id) || (!body))
        return false;
    new_msg = calloc(1, sizeof(message_t));
    if (!new_msg)
        return false;
    strncpy(new_msg->from_id, sender_id, UUID_STR_LEN - 1);
    strncpy(new_msg->to_id, receiver_id, UUID_STR_LEN - 1);
    strncpy(new_msg->message, body, MAX_BODY_LENGTH - 1);
    new_msg->time = time(NULL);
    if (!db->dms) {
        db->dms = new_msg;
        return true;
    }
    curr = db->dms;
    while (curr->next)
        curr = curr->next;
    curr->next = new_msg;
    return true;
}

static void notify_receiver_if_online(server_t *srv,
    const char *receiver_id, const char *sender_id, const char *body)
{
    client_t *curr = srv->clients;

    while (curr) {
        if (curr->logged && (strcasecmp(curr->user_id, receiver_id) == 0))
            dprintf(curr->socket_fd, "%s \"%s\" \"%s\"\n",
                CODE_PRIVATE_MSG, sender_id, body);
        curr = curr->next;
    }
}

void handle_send(server_t *srv, client_t *cli, command_t *cmd)
{
    user_t *receiver = NULL;

    if (!cli->logged)
        return (void)dprintf(cli->socket_fd, "%s Not logged in\n",
            CODE_FORBIDDEN);
    if (cmd->arg_count != 2)
        return (void)dprintf(cli->socket_fd, "%s Parameters error\n",
            CODE_BAD_PARAMS);
    receiver = get_user_by_id(srv->data->users, cmd->args[0]);
    if (!receiver)
        return (void)dprintf(cli->socket_fd, "%s User not found\n",
            CODE_NOT_FOUND);
    if (!append_private_message(srv->data, cli->user_id, receiver->id,
        cmd->args[1]))
        return (void)dprintf(cli->socket_fd, "%s Message send failed\n",
            CODE_SERVER_ERROR);
    dprintf(cli->socket_fd, "%s \"%s\" \"%s\"\n", CODE_PRIVATE_MSG,
        receiver->id, cmd->args[1]);
    server_event_private_message_sended(cli->user_id, receiver->id,
        cmd->args[1]);
    if (strcasecmp(cli->user_id, receiver->id) != 0)
        notify_receiver_if_online(srv, receiver->id, cli->user_id,
            cmd->args[1]);
}

void handle_messages(server_t *srv, client_t *cli, command_t *cmd)
{
    user_t *other = NULL;
    message_t *curr = NULL;

    if (!cli->logged)
        return (void)dprintf(cli->socket_fd, "%s Not logged in\n",
            CODE_FORBIDDEN);
    if (cmd->arg_count != 1)
        return (void)dprintf(cli->socket_fd, "%s Parameters error\n",
            CODE_BAD_PARAMS);
    other = get_user_by_id(srv->data->users, cmd->args[0]);
    if (!other)
        return (void)dprintf(cli->socket_fd, "%s User not found\n",
            CODE_NOT_FOUND);
    curr = srv->data->dms;
    while (curr) {
        if (is_conversation_match(curr, cli->user_id, other->id))
            dprintf(cli->socket_fd, "%s \"%s\" \"%ld\" \"%s\"\n",
                CODE_SUCCESS, curr->from_id, (long)curr->time,
                curr->message);
        curr = curr->next;
    }
}
