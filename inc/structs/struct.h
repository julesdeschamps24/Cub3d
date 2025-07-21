/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 01:14:19 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/04 00:16:11 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include "libft.h"
# include "mlx.h"
# include <stdio.h>
# include <stdbool.h>

typedef enum s_rgb
{
	RED,
	GREEN,
	BLUE
}	t_rgb;

typedef enum s_cardinals
{
	NORTH,
	SOUTH,
	WEST,
	EST
}				t_cardinals;

typedef struct s_keys
{
	bool w;
	bool s;
	bool a;
	bool d;
	bool arr_d;
	bool arr_u;
	bool arr_r;
	bool arr_l;
}			t_keys;

typedef struct s_2_vectors
{
	double	x;
	double	y;
}	t_2_vectors;

typedef struct s_3_vectors
{
	double	x;
	double	y;
	double	z;
}	t_3_vectors;

typedef struct	s_data 
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_length;
	int		endian;
}				t_data;

typedef struct s_sprite
{
	t_data  data;
	char	*img_path;
	int		img_w;
	int		img_h;

}				t_sprite;

typedef struct s_textures
{
	int			ceiling_color;
	int			floor_color;
	t_sprite		cardinals[4];
	// t_sprite 		entities[4];
	// t_sprite 		door;
}				t_textures;

typedef struct s_game
{
	char	**map;
	char	player_direction;
	int		player_x;
	int		player_y;
}	t_game;

typedef struct s_minimap
{
	int		max;
	int		offset_x;
	int		offset_y;
	float	scaled_player_x;
	float	scaled_player_y;
	int		global_offset;
	int		scale;
	int		orientation;
}	t_minimap;

typedef struct s_args
{
	t_game		game;
	t_data		render[2];
	t_textures	surfaces;
	t_minimap	minimap;
	t_keys		keys;
	int			current_img;
	void		*mlx_ptr;
	void		*win_ptr;
}				t_args;

#endif
