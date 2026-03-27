/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** command_parser.c
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "parser.h"

static int get_quoted_arg(char **ptr, command_t *cmd)
{
    char *start = *ptr + 1;
    char *end = strchr(start, '"');

    if (!end)
        return -1;
    *end = '\0';
    if (cmd->arg_count < MAX_ARGS) {
        cmd->args[cmd->arg_count] = strdup(start);
        cmd->arg_count++;
    }
    *ptr = end + 1;
    return 0;
}

static void strip_newlines(char *raw)
{
    char *p = strchr(raw, '\n');

    if (p)
        *p = '\0';
    p = strchr(raw, '\r');
    if (p)
        *p = '\0';
}

static int process_args(char *p, command_t *cmd)
{
    while (*p) {
        if ((*p == ' ') || (*p == '\t')) {
            p++;
            continue;
        }
        if ((*p != '"') || (get_quoted_arg(&p, cmd) < 0))
            return -1;
    }
    return 0;
}

int parse_command(char *raw, command_t *cmd)
{
    char *p = raw;
    char *space = NULL;

    memset(cmd, 0, sizeof(command_t));
    if ((!raw) || (*raw == '\0'))
        return -1;
    strip_newlines(raw);
    space = strchr(raw, ' ');
    if (space) {
        *space = '\0';
        cmd->name = strdup(p);
        return process_args(space + 1, cmd);
    }
    cmd->name = strdup(p);
    return 0;
}

void free_command(command_t *cmd)
{
    if (!cmd)
        return;
    if (cmd->name)
        free(cmd->name);
    for (int i = 0; i < cmd->arg_count; i++) {
        if (cmd->args[i])
            free(cmd->args[i]);
    }
}
