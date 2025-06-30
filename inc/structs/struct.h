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
# include "mlx_int.h"

# define BUFSIZE 4096

typedef struct s_textures
{
	int			ceiling_color;
	int			floor_color;
	t_img		s_texture;
	t_img		w_texture;
	t_img		e_texture;
	t_img		n_texture;
	t_img		sprite;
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
