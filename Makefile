# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: praucq <praucq@student.s19.be>             +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/30 10:34:48 by praucq            #+#    #+#              #
#    Updated: 2025/11/04 20:12:03 by praucq           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

CFLAGS = -Wall -Wextra -Werror

SRC = sources
PAR = $(SRC)/parser
ERR = $(SRC)/error
STR = $(SRC)/struct
GNL = gnl

MY_SOURCES =	$(SRC)/main.c \
				$(SRC)/cleaner.c \
				$(SRC)/printer.c \
				$(STR)/map.c \
				$(PAR)/parser_map.c \
				$(PAR)/parser_textures.c \
				$(PAR)/parser_utils.c \
				$(PAR)/check_textures.c \
				$(PAR)/map_checker.c \
				$(PAR)/map_issues_handlers.c \
				$(PAR)/map_wall_checker.c \
				$(ERR)/error.c \
				$(ERR)/error_textures.c \
				$(GNL)/ft_get_next_line.c \
				$(GNL)/ft_get_next_line_utils.c


MY_INCLUDES = 	includes/parser.h \
				includes/error.h \
				includes/cleaner.h \
				includes/printer.h \
				includes/struct/map.h \
				includes/struct/simulation.h \
				gnl/ft_get_next_line.h

MY_LIBRARY = libft/libft.a

MINILIBX_LIBRARY = mlx_linux/libmlx_Linux.a

OBJ_DIR = obj

MY_OBJECTS = $(addprefix $(OBJ_DIR)/,$(MY_SOURCES:%.c=%.o))

$(OBJ_DIR)/%.o : %.c
	@mkdir -p obj
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(OBJ_DIR)/$(SRC)
	@mkdir -p $(OBJ_DIR)/$(PAR)
	@mkdir -p $(OBJ_DIR)/$(STR)
	@mkdir -p $(OBJ_DIR)/$(ERR)
	@mkdir -p $(OBJ_DIR)/$(GNL)
	cc $(CFLAGS) -Iincludes -c $< -o $@

all: $(NAME)

$(NAME): $(MY_LIBRARY) $(MINILIBX_LIBRARY) $(MY_OBJECTS)
	cc $(CFLAGS) $(MY_OBJECTS) -Lmlx_linux $(MY_LIBRARY) $(MINILIBX_LIBRARY) -Imlx_linux -lXext -lX11 -lm -lz -o $(NAME)

$(MY_LIBRARY):
	cd libft && make

$(MINILIBX_LIBRARY):
	cd mlx_linux && make
	
library:
	cd libft && make && make clean

clean:
	rm -rf $(OBJ_DIR)
	cd libft && make clean
	cd mlx_linux && make clean

fclean: clean
	cd libft && make fclean
	cd mlx_linux && make clean
	rm -f cub3D

re: fclean all

.PHONY: all clean fclean re