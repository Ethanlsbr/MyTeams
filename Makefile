##
## EPITECH PROJECT, 2025
## my_teams
## File description:
## Root Makefile
##

all:
	@$(MAKE) --no-print-directory -C server
	@$(MAKE) --no-print-directory -C client

clean:
	@$(MAKE) --no-print-directory -C server clean
	@$(MAKE) --no-print-directory -C client clean

fclean:
	@$(MAKE) --no-print-directory -C server fclean
	@$(MAKE) --no-print-directory -C client fclean

re:
	@$(MAKE) --no-print-directory -C server re
	@$(MAKE) --no-print-directory -C client re

.PHONY:	all clean fclean re
