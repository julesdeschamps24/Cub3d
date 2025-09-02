# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sacgarci <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/28 02:15:19 by sacgarci          #+#    #+#              #
#    Updated: 2025/07/04 00:54:18 by sacha            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
NAME = cub3D
HEADER = inc/cub3d.h
SRCS = src/main.c \
	   src/parsing/parsing.c \
	   src/parsing/texture.c \
	   src/parsing/parse_map.c \
	   src/parsing/map_splitter.c \
	   src/parsing/check_content.c \
	   src/parsing/extract_identifier.c \
	   src/parsing/extract_bound.c \
	   src/init/mlx_init.c \
	   src/init/init_pointers.c \
	   src/init/setup_game.c \
	   src/init/init_entities.c \
	   src/game/game_disptach.c \
	   src/game/finish_game.c \
	   src/game/move_player.c \
	   src/game/player_utils.c \
	   src/game/minimap.c \
	   src/game/draw_player.c \
	   src/game/draw_pixels.c \
	   src/game/key_management.c \
	   src/game/obj_management.c \
	   src/game/obj_management_utils.c \
	   src/game/mouse_management.c \
	   src/game/door_management.c \
	   src/game/init_raycast.c \
	   src/game/cast_rays.c \
	   src/error/error.c \
	   src/free/free_struct.c \
	   src/free/destroy_img.c 

OBJS = $(SRCS:.c=.o)
CFLAGS = -Wall -Wextra -Werror -g -I libft -I minilibx-linux -I inc -I inc/parsing -I inc/game #TODO -Werror flag
MLX = minilibx-linux/libmlx.a
LDFLAGS =  $(LIBFT) $(MLX) $(shell pkg-config --libs x11 xext)
LIBFT = libft/libft.a

ARGS = maps/test_bonus.cub

all:$(NAME)

$(NAME): $(MLX) $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME) -lm

%.o : %.c $(HEADER_BONUS) $(HEADER)
	$(CC) $(CFLAGS) $< -c -o $@

$(LIBFT):
	make -C libft

$(MLX): minilibx-linux
	make -C minilibx-linux

minilibx-linux:
	git clone https://github.com/42Paris/minilibx-linux.git

fclean: clean
	rm -f $(NAME) $(LIBFT) $(MLX)

clean:
	make clean -C libft
	make clean -C minilibx-linux
	rm -f $(OBJS)


run: all
	./$(NAME) $(ARGS)

run2: all
	valgrind --show-leak-kinds=all --leak-check=full --track-fds=yes ./$(NAME) $(ARGS)

re: fclean all

.PHONY: all fclean clean run run2 re 
