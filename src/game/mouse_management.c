/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_management.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 01:08:24 by sacgarci          #+#    #+#             */
/*   Updated: 2025/08/08 01:08:24 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"
#include "defined_values.h"
#include "cub3d.h"
#include <math.h>

int	mouse_move(int x, int y, t_args *args)
{
	float	cos_val;
	float	sin_val;
	float	diff;
	int		rotation_to_add;

	(void) y;
	diff = (x - WIDTH / 2) * 0.03;											//GET DIFF POS
	mlx_mouse_move(args->mlx_ptr, args->win_ptr, WIDTH / 2, HEIGHT / 2);	//REPOSITION TO CENTER
	cos_val = cos(diff * M_PI / 180);
	sin_val = sin(diff * M_PI / 180);
	calc_player_dir(&args->player.player_dir, sin_val, cos_val);			//RECALC DIR
	calc_player_dir(&args->raycast.cam_plane, sin_val, cos_val);
	args->mouse.diff_pos += diff;											//ADD CURR DIFF TO REST DIFF
	rotation_to_add = args->mouse.diff_pos / 1;
	if (rotation_to_add != 0)												//CHECK IF ABLE TO INCREASE ROTATION ANGLE
	{
		args->mouse.diff_pos -= rotation_to_add;
		args->player.orientation = (int)(360 + args->player.orientation + rotation_to_add) % 360;
		args->player.orientation_rad = args->player.orientation * M_PI / 180;
	}
	return (0);
}
