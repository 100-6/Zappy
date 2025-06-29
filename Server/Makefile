##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

CC 		= gcc

CFLAGS 	= -Wall -Wextra -I./include

CMD_GUI		=	src/cmd_handling/gui/cmd_msz.c				\
				src/cmd_handling/gui/cmd_ppo.c				\
				src/cmd_handling/gui/cmd_tna.c				\
				src/cmd_handling/gui/cmd_pin.c		  		\
				src/cmd_handling/gui/cmd_bct.c		  		\
				src/cmd_handling/gui/cmd_mct.c		  		\
				src/cmd_handling/gui/cmd_plv.c		  		\
				src/cmd_handling/gui/cmd_sgt.c		  		\
				src/cmd_handling/gui/cmd_sst.c		  		\
				src/cmd_handling/gui/gui_command.c		  	\

CMD_PLAYER	=	src/cmd_handling/player/cmd_forward.c		\
				src/cmd_handling/player/cmd_right.c			\
				src/cmd_handling/player/cmd_left.c			\
				src/cmd_handling/player/cmd_inventory.c		\
				src/cmd_handling/player/cmd_connect_nbr.c	\
				src/cmd_handling/player/player_command.c	\
				src/cmd_handling/player/cmd_broadcast.c		\
				src/cmd_handling/player/cmd_eject.c			\
				src/cmd_handling/player/cmd_take.c			\
				src/cmd_handling/player/cmd_set.c			\
				src/cmd_handling/player/cmd_look.c			\
				src/cmd_handling/player/cmd_fork.c			\
				src/cmd_handling/player/cmd_incantation.c	\

EVENT		=	src/gui_protocol/broadcast_event.c					\
				src/gui_protocol/connection_event.c					\
				src/gui_protocol/death_event.c						\
				src/gui_protocol/drop_event.c 						\
				src/gui_protocol/expulsion_event.c					\
				src/gui_protocol/incantation_event.c				\
				src/gui_protocol/inventory_event.c					\
				src/gui_protocol/level_event.c						\
				src/gui_protocol/position_event.c					\
				src/gui_protocol/take_event.c						\
				src/gui_protocol/egg_laid_event.c					\
				src/gui_protocol/all_ressource_tile_event.c			\
				src/gui_protocol/map_size_event.c					\
				src/gui_protocol/team_event.c						\
				src/gui_protocol/time_unit_event.c					\
				src/gui_protocol/fork_event.c						\
				src/gui_protocol/death_egg_event.c					\
				src/gui_protocol/player_connect_to_egg_event.c		\
				src/gui_protocol/ressource_tile_event.c				\

TOOL		=	src/tool/my_str_to_word_array.c 			\
				src/tool/str_utils.c						\
				src/tool/free_double_char.c		 			\
				src/tool/my_strdup.c			 			\
				src/tool/get_random.c			 			\
				src/tool/direction.c			 			\
				src/tool/movement.c 						\
				src/tool/resource.c 						\
				src/tool/look_utils.c 						\
				src/tool/look_position.c					\
				src/tool/eggs_handling.c					\
				src/tool/incantation.c 						\
				src/tool/server_utils.c 					\
				src/tool/resource_spawn.c 					\
				src/tool/copy_double_char.c					\
				src/tool/response_manager.c					\
				src/tool/response_utils.c					\
				src/tool/no_word.c							\
				src/tool/replace_tabs_with_space.c			\
				src/tool/dynamic_buffer.c 					\

SRC 		= 	main.c 										\
				src/server.c								\
				src/client_management.c 					\
				src/handle_client_message.c 				\
				src/handle_new_connection.c 				\
				src/parse_arguments.c 						\
				src/init_server.c 							\
				src/gui_protocol.c						    \
				src/life_system.c							\
				src/map.c									\
				src/end_game.c 								\
				src/process_pending_connections.c 			\
				$(TOOL)										\
				$(CMD_GUI)									\
				$(CMD_PLAYER)								\
				$(EVENT)									\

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
