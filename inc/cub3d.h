/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:51:47 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/04 02:10:36 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "mlx.h"
# include "libft.h"
# include "struct.h"
# include <math.h>

int		end_game(t_args *args);
int		process_keys(int keycode, t_args *args);
int		mlx_initialisation(t_args *args);
void	draw_minimap(t_args *args);
void	pixel_put_custom(int x, int y, t_data *img, int color);
t_args	*init_args( void );

#endif
