##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

CC 		= gcc

CFLAGS 	= -Wall -Wextra -std=c99 -I./include

SRC 	= 	src/main.c 			\
      		src/server.c

OBJ 	= 	$(SRC:.c=.o)

NAME 	= 	zappy_server

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: CFLAGS += -g
debug: re

.PHONY: all clean fclean re debug
