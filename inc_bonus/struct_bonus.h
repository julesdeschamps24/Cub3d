/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 01:14:19 by sacgarci          #+#    #+#             */
/*   Updated: 2025/09/03 19:02:16 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_BONUS_H
# define STRUCT_BONUS_H

# include "libft.h"
# include "mlx.h"
# include <stdbool.h>
# include <stdio.h>

typedef enum s_rgb
{
	RED,
	GREEN,
	BLUE
}					t_rgb;

typedef enum s_cardinals
{
	NORTH,
	SOUTH,
	WEST,
	EST
}					t_cardinals;

typedef enum s_keys
{
	UP = 1 << 0,
	DOWN = 1 << 1,
	LEFT = 1 << 2,
	RIGHT = 1 << 3,
	UP_ARR = 1 << 4,
	DOWN_ARR = 1 << 5,
	L_POV = 1 << 6,
	R_POV = 1 << 7
}					t_keys;

typedef struct s_2_int_vectors
{
	int				x;
	int				y;
}					t_2_int_vectors;

typedef struct s_2_vectors
{
	float			x;
	float			y;
}					t_2_vectors;

typedef struct s_3_vectors
{
	float			x;
	float			y;
	float			z;
}					t_3_vectors;

typedef struct s_data
{
	void			*img;
	char			*addr;
	int				bpp;
	int				line_length;
	int				endian;
}					t_data;

typedef struct s_sprite_proj
{
	int				screen_x;
	t_2_int_vectors	first;
	t_2_int_vectors	last;
	int				witdh;
	int				height;
	float			camera_depth;
}					t_sprite_proj;

typedef struct s_sprite
{
	t_data			data;
	char			*img_path;
	int				img_w;
	int				img_h;

}					t_sprite;

typedef struct s_entitie
{
	char			*path;
	t_sprite		*sprites;
	float			*zbuffer;
	int				invdet;
	int				total_sprites;
	int				nb_img;
	int				transparent_color;
}					t_entitie;

typedef struct s_textures
{
	int				ceiling_color;
	int				floor_color;
	t_sprite		cardinals[4];
	t_sprite		door;
	t_entitie		enemie;
}					t_textures;

typedef struct s_game
{
	char			**map;
	char			player_direction;
	int				player_x;
	int				player_y;
}					t_game;

typedef struct s_minimap
{
	int				max;
	int				offset_x;
	int				offset_y;
	int				global_offset;
	int				scale;
	bool			draw_hitbox;
}					t_minimap;

typedef struct s_player
{
	t_2_vectors		player_scaled;
	t_2_vectors		player_dir;
	float			speed;
	float			orientation;
	float			orientation_rad;
}					t_player;

typedef struct s_raycasting
{
	t_2_vectors		cam_plane;
	t_2_vectors		ray_dir;
	t_2_vectors		side_dist;
	t_2_vectors		delta_dist;
	t_2_vectors		player_on_map;
	t_sprite		*curr_texture;
	int				curr_x;
	int				curr_texture_dir;
	int				curr_texture_type;
}					t_raycasting;

typedef struct s_mouse
{
	t_2_vectors		last_pos;
	float			diff_pos;
	int				mode;
}					t_mouse;

typedef struct s_args
{
	t_game			game;
	t_data			render;
	t_textures		surfaces;
	t_minimap		minimap;
	t_player		player;
	t_raycasting	raycast;
	t_keys			keys;
	t_mouse			mouse;
	void			*mlx_ptr;
	void			*win_ptr;
}					t_args;

#endif
