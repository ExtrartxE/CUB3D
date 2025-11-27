# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: praucq <praucq@student.s19.be>             +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/10/14 11:02:27 by praucq            #+#    #+#              #
#    Updated: 2025/03/28 14:19:31 by praucq           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a

SRC_DIR = .
INC_DIR = .

MY_SOURCES =	$(SRC_DIR)/ft_atoi.c $(SRC_DIR)/ft_bzero.c \
				$(SRC_DIR)/ft_calloc.c $(SRC_DIR)/ft_isalnum.c \
				$(SRC_DIR)/ft_isalpha.c $(SRC_DIR)/ft_isascii.c \
				$(SRC_DIR)/ft_isdigit.c $(SRC_DIR)/ft_isprint.c \
				$(SRC_DIR)/ft_itoa.c $(SRC_DIR)/ft_memchr.c \
				$(SRC_DIR)/ft_memcmp.c $(SRC_DIR)/ft_memcpy.c \
				$(SRC_DIR)/ft_memmove.c $(SRC_DIR)/ft_memset.c \
				$(SRC_DIR)/ft_putchar_fd.c $(SRC_DIR)/ft_putendl_fd.c \
				$(SRC_DIR)/ft_putnbr_fd.c $(SRC_DIR)/ft_putstr_fd.c \
				$(SRC_DIR)/ft_split.c $(SRC_DIR)/ft_strchr.c \
				$(SRC_DIR)/ft_strdup.c $(SRC_DIR)/ft_striteri.c \
				$(SRC_DIR)/ft_strjoin.c $(SRC_DIR)/ft_strlcat.c \
				$(SRC_DIR)/ft_strlcpy.c $(SRC_DIR)/ft_strlen.c \
				$(SRC_DIR)/ft_strmapi.c $(SRC_DIR)/ft_strncmp.c \
				$(SRC_DIR)/ft_strnstr.c $(SRC_DIR)/ft_strrchr.c \
				$(SRC_DIR)/ft_strtrim.c $(SRC_DIR)/ft_substr.c \
				$(SRC_DIR)/ft_tolower.c $(SRC_DIR)/ft_toupper.c

MY_SOURCES_BONUS =	$(SRC_DIR)/ft_lstnew_bonus.c \
					$(SRC_DIR)/ft_lstadd_front_bonus.c \
					$(SRC_DIR)/ft_lstsize_bonus.c \
					$(SRC_DIR)/ft_lstlast_bonus.c \
					$(SRC_DIR)/ft_lstadd_back_bonus.c \
					$(SRC_DIR)/ft_lstdelone_bonus.c \
					$(SRC_DIR)/ft_lstclear_bonus.c \
					$(SRC_DIR)/ft_lstiter_bonus.c \
					$(SRC_DIR)/ft_lstmap_bonus.c

MY_SOURCES_OTHER =	$(SRC_DIR)/ft_printf.c $(SRC_DIR)/ft_print_int_to_hex.c \
					$(SRC_DIR)/ft_print_address.c \


MY_INCLUDES =	$(INC_DIR)/libft.h

CFLAGS = -Wall -Wextra -Werror

MY_OBJECTS = $(MY_SOURCES:.c=.o)

MY_OBJECTS_BONUS = $(MY_SOURCES_BONUS:.c=.o)

MY_OBJECTS_OTHER = $(MY_SOURCES_OTHER:.c=.o)

.c.o:$(MY_SOURCES) $(MY_SOURCES_BONUS) $(MY_SOURCES_OTHER)
	cc $(CFLAGS) -c -o $@ $<

$(NAME):$(MY_OBJECTS) $(MY_OBJECTS_BONUS) $(MY_OBJECTS_OTHER)
	ar rc $@ $^

all:$(NAME)

clean:
	rm -f $(MY_OBJECTS) $(MY_OBJECTS_BONUS) $(MY_OBJECTS_OTHER)

fclean: clean
	rm -f $(NAME)

re: fclean $(NAME)

.PHONY: all clean fclean re