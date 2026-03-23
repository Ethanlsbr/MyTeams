##
## EPITECH PROJECT, 2025
## my_teams
## File description:
## Root Makefile
##

all:
	$(MAKE) -C server

clean:
	$(MAKE) -C server clean

fclean:
	$(MAKE) -C server fclean

re:
	$(MAKE) -C server re

.PHONY:	all clean fclean re
