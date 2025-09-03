/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_management_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 01:08:24 by sacgarci          #+#    #+#             */
/*   Updated: 2025/09/03 17:45:18 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "defined_values_bonus.h"
#include <math.h>

int	mouse_move(int x, int y, t_args *args)
{
	float	cos_val;
	float	sin_val;
	float	diff;
	int		rotation_to_add;

	if (args->mouse.mode == 0)
		return (0);
	(void)y;
	diff = (x - WIDTH / 2) * 0.03;
	mlx_mouse_move(args->mlx_ptr, args->win_ptr, WIDTH / 2, HEIGHT / 2);
	cos_val = cos(diff * M_PI / 180);
	sin_val = sin(diff * M_PI / 180);
	calc_player_dir(&args->player.player_dir, sin_val, cos_val);
	calc_player_dir(&args->raycast.cam_plane, sin_val, cos_val);
	args->mouse.diff_pos += diff;
	rotation_to_add = args->mouse.diff_pos / 1;
	if (rotation_to_add != 0)
	{
		args->mouse.diff_pos -= rotation_to_add;
		args->player.orientation = (int)(360 + args->player.orientation
				+ rotation_to_add) % 360;
		args->player.orientation_rad = args->player.orientation * M_PI / 180;
	}
	return (0);
}

int	mouse_handler(int button, int x, int y, t_args *args)
{
	(void)x;
	(void)y;
	if (button == 3)
	{
		if (args->mouse.mode == 1)
		{
			args->mouse.mode = 0;
			mlx_mouse_show(args->mlx_ptr, args->win_ptr);
		}
		else
		{
			args->mouse.mode = 1;
			mlx_mouse_hide(args->mlx_ptr, args->win_ptr);
		}
	}
	return (0);
}
