/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 01:14:19 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/27 01:14:19 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include "libft.h"
# include "mlx.h"

# define BUFSIZE 4096
# define NB_CARD 4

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

typedef struct s_img
{
	void		*mlx_ptr;
	void		*img_ptr;
	char		*img_path;
	int			img_w;
	int			img_h;

}				t_img;

typedef struct s_textures
{
	int			ceiling_color;
	int			floor_color;
	t_img		cardinals[4];
	// t_img 		sprite[4];
	// t_img 		door[4];
}				t_textures;

typedef struct s_game
{
	char	**map;
	char	player_direction;
	int		player_x;
	int		player_y;
}	t_game;

typedef struct s_args
{
	t_game		game;
	t_textures	surfaces;
}				t_args;

#endif
