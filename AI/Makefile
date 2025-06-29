##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

AI 			= zappy_ai
PYTHON_MAIN = src/main.py

all: $(AI)

$(AI): $(PYTHON_MAIN)
	chmod +x $(PYTHON_MAIN)
	ln -sf $(PYTHON_MAIN) $(AI)

clean:
	rm -f $(AI)

fclean: clean

re: fclean all

.PHONY: all clean fclean re
