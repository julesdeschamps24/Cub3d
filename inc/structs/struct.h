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

# include "mlx.h"
# include "mlx_int.h"
# include "libft.h"

typedef struct s_textures
{
	int		ceiling_color;
	int		floor_color;
	t_img	S_texture;
	t_img	W_texture;
	t_img	E_texture;
	t_img	N_texture;
}	t_textures;

typedef struct s_args
{
	char		**map;
	t_textures	surfaces;
}	t_args;

#endif
