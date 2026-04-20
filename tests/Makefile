NAME = unit_tests
BUILD_DIR = build

CC = gcc
RM = rm -rf

CRITERION_FLAGS = $(shell pkg-config --cflags --libs criterion 2>/dev/null || echo -lcriterion)

CFLAGS = -std=gnu17 -Wall -Wextra -Werror --coverage \
	-I../server/include \
	-I../libs/myteams
LDFLAGS = --coverage $(CRITERION_FLAGS) -luuid

TEST_SRCS = \
	test_parser.c \
	test_teams_utils.c \
	test_thread_comment_utils.c \
	test_cmd_help.c

APP_SRCS = \
	../server/src/command_parser.c \
	../server/src/commands/teams/teams_utils.c \
	../server/src/commands/thread/thread_utils.c \
	../server/src/commands/comment/comment_utils.c \
	../server/src/commands/cmd_help.c

SRCS = $(TEST_SRCS) $(APP_SRCS)
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) -c $< -o $@ $(CFLAGS)

run: $(NAME)
	./$(NAME)

coverage: run
	@if command -v gcovr >/dev/null 2>&1; then \
		gcovr -r .. --filter ../server/src --filter . --txt; \
	else \
		echo "gcovr is not installed. Install it with: sudo apt-get install -y gcovr"; \
	fi

clean:
	@$(RM) $(BUILD_DIR)
	@$(RM) *.gcda *.gcno *.gcov

fclean: clean
	@$(RM) $(NAME)

re: fclean all

.PHONY: all run coverage clean fclean re
