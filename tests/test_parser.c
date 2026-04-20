#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"

Test(parser, parse_simple_command_without_args)
{
    command_t cmd;
    char raw[] = "/help";

    cr_assert_eq(parse_command(raw, &cmd), 0);
    cr_assert_not_null(cmd.name);
    cr_assert_str_eq(cmd.name, "/help");
    cr_assert_eq(cmd.arg_count, 0);

    free_command(&cmd);
}

Test(parser, parse_command_with_quoted_args)
{
    command_t cmd;
    char raw[] = "/create \"team name\" \"team description\"\n";

    cr_assert_eq(parse_command(raw, &cmd), 0);
    cr_assert_str_eq(cmd.name, "/create");
    cr_assert_eq(cmd.arg_count, 2);
    cr_assert_str_eq(cmd.args[0], "team name");
    cr_assert_str_eq(cmd.args[1], "team description");

    free_command(&cmd);
}

Test(parser, parse_command_fails_on_unclosed_quote)
{
    command_t cmd;
    char raw[] = "/create \"team name";

    cr_assert_eq(parse_command(raw, &cmd), -1);
    cr_assert_str_eq(cmd.name, "/create");
    cr_assert_eq(cmd.arg_count, 0);

    free_command(&cmd);
}

Test(parser, parse_command_rejects_unquoted_argument)
{
    command_t cmd;
    char raw[] = "/create team";

    cr_assert_eq(parse_command(raw, &cmd), -1);
    cr_assert_str_eq(cmd.name, "/create");
    cr_assert_eq(cmd.arg_count, 0);

    free_command(&cmd);
}

Test(parser, parse_command_handles_empty_input)
{
    command_t cmd;
    char raw[] = "";

    cr_assert_eq(parse_command(raw, &cmd), -1);
}

Test(parser, free_command_accepts_null)
{
    free_command(NULL);
}
