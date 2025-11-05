# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mgigot <marvin@42.fr>                      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/08/13 14:45:00 by mgigot            #+#    #+#              #
#    Updated: 2023/08/28 10:54:26 by mgigot           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long
CC = gcc
FLAGS = -Wall -Werror -Wextra
MLXFLAGS = -lmlx -framework OpenGL -framework AppKit
OBJ_PATH = obj/
SRC = src/control.c \
		src/error.c \
		src/ft_itoa.c \
		src/ft_split.c \
		src/get_next_line.c \
		src/get_next_line_utils.c \
		src/init_game.c \
		src/init_map.c \
		src/so_long.c \
		src/so_long_utils.c \
		src/so_long_utils2.c \
		src/so_long_utils3.c

OBJ = $(SRC:%.c=%.o)

all: ${NAME}

${NAME}: $(OBJ)
	$(CC) $(FLAGS) $(SRC) $(MLXFLAGS) -o $(NAME)
	@echo " ./so_long created.$(BOLD)"

clean:
	rm -f $(OBJ)
	@echo " object files deleted.$(BOLD)"

fclean: clean
	@rm -f $(NAME) $(OBJ)
	@echo " so_long deleted.$(BOLD)"

re: fclean all

.PHONY: all clean fclean re
