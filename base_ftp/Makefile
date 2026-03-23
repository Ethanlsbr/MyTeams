##
## EPITECH PROJECT, 2025
## my_ftp
## File description:
## Makefile
##

NAME        = myftp
BUILD_DIR   = build

CC          = gcc
RM          = rm -rf

CFLAGS      = -std=gnu17 -Wall -Wextra -Werror -Iinclude

SRCS        =     src/main.c \
                  src/server.c \
                  src/parsing.c \
                  src/client_handler.c \
                  src/socket_utils.c \
                  src/commands/auth/pass.c \
                  src/commands/auth/quit.c \
                  src/commands/auth/user.c \
				  src/commands/file/dele.c \
				  src/commands/file/help.c \
				  src/commands/file/noop.c \
				  src/commands/nav/cdup.c \
				  src/commands/nav/cwd.c \
				  src/commands/nav/pwd.c \
				  src/commands/data/pasv.c \
				  src/commands/data/port.c \
				  src/commands/data/list.c \
				  src/commands/data/retr.c \
				  src/commands/data/stor.c
OBJS        = $(SRCS:%.c=$(BUILD_DIR)/%.o)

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
	@$(CC) $(OBJS) -o $@ $(CFLAGS)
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
