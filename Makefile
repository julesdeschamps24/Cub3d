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
B_NAME = cub3d_bonus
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

B_SRCS = src_bonus/main_bonus.c \
	   src_bonus/parsing/parsing_bonus.c \
	   src_bonus/parsing/texture_bonus.c \
	   src_bonus/parsing/parse_map_bonus.c \
	   src_bonus/parsing/map_splitter_bonus.c \
	   src_bonus/parsing/check_content_bonus.c \
	   src_bonus/parsing/extract_identifier_bonus.c \
	   src_bonus/parsing/extract_bound_bonus.c \
	   src_bonus/init/mlx_init_bonus.c \
	   src_bonus/init/init_pointers_bonus.c \
	   src_bonus/init/setup_game_bonus.c \
	   src_bonus/init/init_entities_bonus.c \
	   src_bonus/game/game_disptach_bonus.c \
	   src_bonus/game/finish_game_bonus.c \
	   src_bonus/game/move_player_bonus.c \
	   src_bonus/game/player_utils_bonus.c \
	   src_bonus/game/minimap_bonus.c \
	   src_bonus/game/draw_player_bonus.c \
	   src_bonus/game/draw_pixels_bonus.c \
	   src_bonus/game/key_management_bonus.c \
	   src_bonus/game/obj_management_bonus.c \
	   src_bonus/game/obj_management_utils_bonus.c \
	   src_bonus/game/mouse_management_bonus.c \
	   src_bonus/game/door_management_bonus.c \
	   src_bonus/game/init_raycast_bonus.c \
	   src_bonus/game/cast_rays_bonus.c \
	   src_bonus/error/error_bonus.c \
	   src_bonus/free/free_struct_bonus.c \
	   src_bonus/free/destroy_img_bonus.c 

OBJS = $(SRCS:.c=.o)
B_OBJS = $(B_SRCS:.c=.o)
CFLAGS = -Wall -Wextra -Werror -g
INC = -I libft -I minilibx-linux -I inc -I inc/parsing -I inc/game
B_INC = -I libft -I minilibx-linux -I inc_bonus -I inc_bonus/parsing -I inc_bonus/game
MLX = minilibx-linux/libmlx.a
LDFLAGS =  $(LIBFT) $(MLX) $(shell pkg-config --libs x11 xext)
LIBFT = libft/libft.a

ARGS = maps/test_bonus.cub

all:$(NAME)

$(NAME): $(MLX) $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(INC) $(OBJS) $(LDFLAGS) -o $(NAME) -lm

bonus:$(B_NAME)

$(B_NAME): $(MLX) $(B_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(B_INC) $(B_OBJS) $(LDFLAGS) -o $(B_NAME) -lm

src/%.o: src/%.c
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

src_bonus/%.o: src_bonus/%.c
	$(CC) $(CFLAGS) $(B_INC) -c $< -o $@

$(LIBFT):
	make -C libft

$(MLX): minilibx-linux
	make -C minilibx-linux

minilibx-linux:
	git clone https://github.com/42Paris/minilibx-linux.git

fclean: clean
	rm -f $(NAME) $(B_NAME) $(LIBFT) $(MLX)

clean:
	make clean -C libft
	make clean -C minilibx-linux
	rm -f $(OBJS) $(B_OBJS)


run: all
	./$(NAME) $(ARGS)

run2: all
	valgrind --show-leak-kinds=all --leak-check=full --track-fds=yes ./$(NAME) $(ARGS)

re: fclean all

.PHONY: all bonus fclean clean run run2 re 
