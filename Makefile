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

all:
	$(MAKE) -C $(LIB_SERV)
	$(MAKE) -C $(LIB_AI)

clean:
	$(MAKE) clean -C $(LIB_SERV)
	$(MAKE) clean -C $(LIB_AI)

fclean:
	$(MAKE) fclean -C $(LIB_SERV)
	$(MAKE) fclean -C $(LIB_AI)

re: fclean all

.PHONY: all clean fclean re
