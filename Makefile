##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

RM          ?= rm -rf

LIB_GUI     = GUI/
LIB_SERV    = Server/
LIB_AI      = AI/

.PHONY: all clean fclean re

all:
	$(MAKE) -C $(LIB_SERV)

clean:
	$(MAKE) clean -C $(LIB_SERV)

fclean:
	$(MAKE) fclean -C $(LIB_SERV)

re: fclean all
