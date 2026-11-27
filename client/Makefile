##
## EPITECH PROJECT, 2025
## my_teams
## File description:
## Client Makefile
##

NAME        = ../myteams_cli
BUILD_DIR   = build

CXX         = g++
RM          = rm -rf

CXXFLAGS    = -std=c++20 -Wall -Wextra -Werror -Iinclude -I ../libs/myteams

SRCS        = $(wildcard src/*.cpp)
OBJS        = $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

LDFLAGS     = -L../libs/myteams -Wl,-rpath,'$$ORIGIN/libs/myteams' -Wl,--no-as-needed -lmyteams -luuid -Wl,--as-needed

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
	@$(CXX) $(OBJS) -o $@ $(CXXFLAGS) $(LDFLAGS)
	$(call PRINT_COMPILE)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	@$(CXX) -c $< -o $@ $(CXXFLAGS)
	$(call PRINT_COMPILE)

clean:
	@$(RM) $(BUILD_DIR)
	$(call PRINT_REMOVE)

fclean: clean
	@$(RM) $(NAME)
	$(call PRINT_REMOVE)

re: fclean all

.PHONY: all clean fclean re
