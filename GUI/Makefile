##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

CXX = g++

CXXFLAGS = -Wall -Wextra -std=c++17 -I./include

SRC	=	src/main.cpp \
			src/utils/argumentsParser.cpp \

OBJ = $(SRC:.cpp=.o)

NAME = zappy_gui

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: CXXFLAGS += -g
debug: re

.PHONY: all clean fclean re debug