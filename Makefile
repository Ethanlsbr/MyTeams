##
## EPITECH PROJECT, 2025
## my_teams
## File description:
## Root Makefile
##

all:
	$(MAKE) -C server
	$(MAKE) -C client

clean:
	$(MAKE) -C server clean
	$(MAKE) -C client clean

fclean:
	$(MAKE) -C server fclean
	$(MAKE) -C client fclean

re:
	$(MAKE) -C server re
	$(MAKE) -C client re

.PHONY:	all clean fclean re
