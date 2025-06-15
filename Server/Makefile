##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

CC 		= gcc

CFLAGS 	= -Wall -Wextra -std=c99 -I./include

SRC 	= 	main.c 								\
      		src/server.c						\
			src/handle_client_message.c 		\
			src/handle_new_connection.c 		\
			src/parse_arguments.c 				\
			src/init_server.c 					\
			src/tool/my_str_to_word_array.c 	\
			src/tool/free_double_char.c		 	\
			src/tool/my_strdup.c			 	\
			src/cmd_handling/gui_command.c		\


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

raw_build:
	$(CC) $(CFLAGS) $(SRC) -o $(NAME) -g3

debug: CFLAGS += -g
debug: re

.PHONY: all clean fclean re debug
