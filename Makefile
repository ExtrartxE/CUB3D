# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: paboute <paboute@student.s19.be>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/30 10:34:48 by praucq            #+#    #+#              #
#    Updated: 2025/12/10 16:07:56 by paboute          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

CFLAGS = -Wall -Wextra

SRC = sources
PAR = $(SRC)/parser
ERR = $(SRC)/error
STR = $(SRC)/struct
MOV = $(SRC)/move
GNL = gnl
RAYCASTING = $(SRC)/raycasting
MLX = $(SRC)/mlx

MY_SOURCES =	$(SRC)/main.c \
				$(SRC)/cleaner.c \
				$(SRC)/quitter.c \
				$(SRC)/hooks.c \
				$(SRC)/utils.c \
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
				$(MOV)/walking.c \
				$(MOV)/collision.c \
				$(MOV)/detection.c \
				$(GNL)/ft_get_next_line.c \
				$(GNL)/ft_get_next_line_utils.c \
				$(RAYCASTING)/init_state.c \
				$(RAYCASTING)/raycasting_move.c \
				$(RAYCASTING)/raycasting_utils.c \
				$(RAYCASTING)/render.c \
				$(RAYCASTING)/render2.c \
				$(MLX)/mlx_utils.c \
				$(MLX)/event.c \
				$(MLX)/keys.c \
				$(MLX)/mlx_setup.c

MY_INCLUDES =	includes/main.h \
				includes/parser.h \
				includes/hooks.h \
				includes/walking.h \
				includes/collision.h \
				includes/error.h \
				includes/cleaner.h \
				includes/utils.h \
				includes/printer.h \
				includes/struct/map.h \
				includes/struct/simulation.h \
				includes/struct/mlx_data.h \
				includes/struct/raycasting.h \

				gnl/ft_get_next_line.h

MY_LIBRARY = libft/libft.a
MINILIBX_LIBRARY = mlx_linux/libmlx.a

OBJ_DIR = obj
MY_OBJECTS = $(addprefix $(OBJ_DIR)/,$(MY_SOURCES:%.c=%.o))

$(OBJ_DIR)/%.o : %.c
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(OBJ_DIR)/$(SRC)
	@mkdir -p $(OBJ_DIR)/$(PAR)
	@mkdir -p $(OBJ_DIR)/$(STR)
	@mkdir -p $(OBJ_DIR)/$(ERR)
	@mkdir -p $(OBJ_DIR)/$(GNL)
	@mkdir -p $(OBJ_DIR)/$(MOV)
	@mkdir -p $(OBJ_DIR)/$(MLX)
	@mkdir -p $(OBJ_DIR)/$(RAYCASTING)
	cc $(CFLAGS) -Iincludes -c $< -o $@

all: $(NAME)

$(NAME): $(MY_LIBRARY) $(MINILIBX_LIBRARY) $(MY_OBJECTS)
	cc $(CFLAGS) $(MY_OBJECTS) $(MY_LIBRARY) \
		-Lmlx_linux -lmlx -lXext -lX11 -lm -o $(NAME)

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
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re library
