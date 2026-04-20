#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "protocol_codes.h"
#include "teams_db.h"

team_t *get_team_by_name(team_t *teams, const char *name);
team_t *get_team_by_id(team_t *teams, const char *id);
bool list_all_teams(team_t *teams, int sockfd);

static int read_all_from_fd(int fd, char *buf, size_t size)
{
    ssize_t total = 0;
    ssize_t n = 0;

    while ((size_t)total < size - 1) {
        n = read(fd, buf + total, size - 1 - (size_t)total);
        if (n <= 0)
            break;
        total += n;
    }
    buf[total] = '\0';
    return (int)total;
}

Test(teams_utils, get_team_by_name_is_case_insensitive)
{
    team_t alpha = {0};
    team_t beta = {0};

    strcpy(alpha.name, "Alpha");
    strcpy(alpha.id, "id-alpha");
    alpha.next = &beta;

    strcpy(beta.name, "Beta");
    strcpy(beta.id, "id-beta");

    cr_assert_eq(get_team_by_name(&alpha, "bEtA"), &beta);
    cr_assert_null(get_team_by_name(&alpha, "gamma"));
}

Test(teams_utils, get_team_by_id_is_case_insensitive)
{
    team_t alpha = {0};
    team_t beta = {0};

    strcpy(alpha.name, "Alpha");
    strcpy(alpha.id, "ABC-123");
    alpha.next = &beta;

    strcpy(beta.name, "Beta");
    strcpy(beta.id, "DEF-456");

    cr_assert_eq(get_team_by_id(&alpha, "def-456"), &beta);
    cr_assert_null(get_team_by_id(&alpha, "missing"));
}

Test(teams_utils, list_all_teams_writes_expected_lines)
{
    int pipefd[2];
    char out[1024] = {0};
    team_t alpha = {0};
    team_t beta = {0};

    cr_assert_eq(pipe(pipefd), 0);

    strcpy(alpha.id, "id-alpha");
    strcpy(alpha.name, "Alpha");
    strcpy(alpha.desc, "First");
    alpha.next = &beta;

    strcpy(beta.id, "id-beta");
    strcpy(beta.name, "Beta");
    strcpy(beta.desc, "Second");

    cr_assert_eq(list_all_teams(&alpha, pipefd[1]), true);
    close(pipefd[1]);

    read_all_from_fd(pipefd[0], out, sizeof(out));
    close(pipefd[0]);

    cr_assert(strstr(out, CODE_SUCCESS " \"id-alpha\" \"Alpha\" \"First\"\n") != NULL);
    cr_assert(strstr(out, CODE_SUCCESS " \"id-beta\" \"Beta\" \"Second\"\n") != NULL);
}

Test(teams_utils, list_all_teams_returns_false_on_null_input)
{
    int pipefd[2];

    cr_assert_eq(pipe(pipefd), 0);
    cr_assert_eq(list_all_teams(NULL, pipefd[1]), false);
    close(pipefd[1]);
    close(pipefd[0]);
}
