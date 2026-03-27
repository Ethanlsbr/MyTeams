/*
** EPITECH PROJECT, 2025
** my_teams
** File description:
** parser.h
*/

#ifndef PARSER_H_
    #define PARSER_H_

    #define MAX_ARGS 14

typedef struct command_s {
    char *name;
    char *args[MAX_ARGS];
    int arg_count;
} command_t;

int parse_command(char *raw_line, command_t *cmd);
void free_command(command_t *cmd);

#endif /* !PARSER_H_ */
