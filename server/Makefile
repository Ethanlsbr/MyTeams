##
## EPITECH PROJECT, 2025
## my_teams
## File description:
## Server Makefile
##

NAME        = ../myteams_server
BUILD_DIR   = build

CC          = gcc
RM          = rm -rf

CFLAGS      = -std=gnu17 -Wall -Wextra -Werror -Iinclude -I ../libs/myteams

SRCS        = $(wildcard src/*.c) \
              $(wildcard src/commands/*.c) \
			  $(wildcard src/save/*.c) \
			  $(wildcard src/load/*.c) \
              $(wildcard src/commands/auth/*.c) \
			  $(wildcard src/commands/teams/*.c) \
			  $(wildcard src/commands/channel/*.c) \
			  $(wildcard src/commands/thread/*.c) \
              $(wildcard src/commands/comment/*.c)	\
              $(wildcard src/commands/user/*.c)	\
              $(wildcard src/commands/subscription/*.c)	\
              $(wildcard src/commands/channels/*.c)
OBJS        = $(SRCS:%.c=$(BUILD_DIR)/%.o)

LDFLAGS     = -L../libs/myteams -Wl,-rpath,'$$ORIGIN/libs/myteams' -lmyteams -luuid

# COLORS
CYBER_OK        = \033[38;5;199m☠\033[0m
CYBER_COMPILE   = \033[38;5;123m⫷ CYBER COMPILED ⫸\033[0m
CYBER_REMOVE    = \033[1;91m⫷ FILES ERASED ⫸\033[0m
CYBER_PATH      = \033[1;38;5;207m
CYBER_ARROW     = \033[1;38;5;214m->\033[0m

define PRINT_COMPILE
	@printf "$(CYBER_OK) $(CYBER_COMPILE) "
	@printf "$(CYBER_ARROW) $(CYBER_PATH)$@\033[0m\n"
endef

define PRINT_REMOVE
	@printf "$(CYBER_OK) $(CYBER_REMOVE)"
	@printf "$(CYBER_ARROW) $(CYBER_PATH)$(NAME)\033[0m\n"
endef

###############################################################################

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(OBJS) -o $@ $(CFLAGS) $(LDFLAGS)
	$(call PRINT_COMPILE)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) -c $< -o $@ $(CFLAGS)
	$(call PRINT_COMPILE)

clean:
	@$(RM) $(BUILD_DIR)
	$(call PRINT_REMOVE)

fclean: clean
	@$(RM) $(NAME)
	$(call PRINT_REMOVE)

re: fclean all

.PHONY: all clean fclean re
