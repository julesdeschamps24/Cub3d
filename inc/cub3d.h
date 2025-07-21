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

# include "libft.h"
# include "mlx.h"
# include "struct.h"
# include <math.h>

int		end_game(t_args *args);
int		process_keys(int keycode, t_args *args);
void	move_player(t_args *args, int radius_from_up, int speed);
int	key_release(int keycode, t_args *args);
int	key_press(int keycode, t_args *args);
int		mlx_initialisation(t_args *args);
int	update_keys(t_args *args);
int		draw_minimap(t_args *args);
void	pixel_put_custom(int x, int y, t_data *img, int color);
void	draw_rays(t_args *args, int nb_rays);
unsigned int get_pixel_color(int x, int y, t_data *img);
int		game_dispatch(t_args *args);
t_args	*init_args(void);
void	setup_game(t_args *args);

#endif
