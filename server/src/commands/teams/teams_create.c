/*
** EPITECH PROJECT, 2025
** G-NWP-400-LYN-4-1-myteams-2
** File description:
** teams_create.c
*/

#include "server.h"

bool check_teams(team_t *teams, const char *name)
{
    team_t *teams_cpy = teams;

    while (teams_cpy != NULL) {
        if (strcasecmp(teams_cpy->name, name) == 0) {
            return true;
        }
        teams_cpy = teams_cpy->next;
    }
    return false;
}

team_t *add_teams_node(const char *name, const char *desc, const char *user_id)
{
    team_t *new_team;
    uuid_t uuid;

    if ((!name) || (!desc) || (!user_id))
        return NULL;
    new_team = malloc(sizeof(team_t));
    if (!new_team)
        return NULL;
    strcpy(new_team->name, name);
    strcpy(new_team->desc, desc);
    uuid_generate(uuid);
    uuid_unparse(uuid, new_team->id);
    new_team->subs = NULL;
    new_team->channels = NULL;
    add_subscription(new_team, user_id);
    channels_create(new_team, "General", "Default Channel");
    server_event_team_created(new_team->id, new_team->name, user_id);
    new_team->next = NULL;
    return new_team;
}

static bool attach_team_to_list(team_t *teams, const char *name,
    const char *desc, const char *user_id)
{
    team_t *teams_cpy = teams;

    while (teams_cpy != NULL) {
        if (teams_cpy->next == NULL) {
            teams_cpy->next = add_teams_node(name, desc, user_id);
            return teams_cpy->next != NULL;
        }
        teams_cpy = teams_cpy->next;
    }
    return false;
}

// Create a new team.
// Return true if creation is successfull, false otherwise.
//
// teams -> Whole teams struct
// name -> Name of the new team
// desc -> Description of the new team
// user_id -> Id of the user who created the new team
bool teams_create(team_t **teams, const char *name,
    const char *desc, const char *user_id)
{
    team_t *new_team;

    if ((!teams) || (!name) || (!desc) || (!user_id))
        return false;
    if (check_teams(*teams, name))
        return false;
    if (!*teams) {
        new_team = add_teams_node(name, desc, user_id);
        if (!new_team)
            return false;
        *teams = new_team;
        return true;
    }
    return attach_team_to_list(*teams, name, desc, user_id);
}
