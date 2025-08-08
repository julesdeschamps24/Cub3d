/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_disptach.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 09:08:52 by judescha          #+#    #+#             */
/*   Updated: 2025/07/21 11:18:21 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "mlx_manager.h"
#include "raycasting.h"
#include "struct.h"
#include "defined_values.h"
#include <sys/time.h>

void	ms_sleep(int ms)
{
	long int		elapsed;
	struct timeval	start;
	struct timeval	now;

	gettimeofday(&start, NULL);
	while (1)
	{
		gettimeofday(&now, NULL);
		elapsed = (now.tv_sec - start.tv_sec) * 1000 + (now.tv_usec
				- start.tv_usec) / 1000;
		if (elapsed >= ms)
			break ;
	}
}

static void	update_mouse_dir(t_args *args)
{
	int		x;
	int		y;
	int		diff;
	float	cos_val;
	float	sin_val;

	mlx_mouse_get_pos(args->mlx_ptr, args->win_ptr, &x, &y);
	diff = (x - args->mouse.last_pos.x) * 0.1;
	cos_val = cos((diff) * M_PI / 180);
	sin_val = sin((diff) * M_PI / 180);
	calc_player_dir(&args->player.player_dir, sin_val, cos_val);
	calc_player_dir(&args->raycast.cam_plane, sin_val, cos_val);
	args->player.orientation = (360 + (int)args->player.orientation + (int)(diff)) % 360;
	args->player.orientation_rad = args->player.orientation * M_PI / 180;
	args->mouse.last_pos.x = x;
	args->mouse.last_pos.y = y;
	if (x == WIDTH - 1 && diff > 0)
		mlx_mouse_move(args->mlx_ptr, args->win_ptr, 0, y);
	else if (x == 0 && diff < 0)
		mlx_mouse_move(args->mlx_ptr, args->win_ptr, WIDTH - 1, y);
}

int	render(t_args *args)
{
//	ms_sleep(20);
	update_keys(args);
	update_mouse_dir(args);
	raycasting(args);
	draw_minimap(args);
	draw_player(args);
	mlx_put_image_to_window(args->mlx_ptr, args->win_ptr,
		args->render[args->current_img].img, 0, 0);
	return (0);
}

int	game_dispatch(t_args *args)
{
	mlx_loop_hook(args->mlx_ptr, render, args);
	mlx_mouse_hide(args->mlx_ptr, args->win_ptr);
	mlx_clear_window(args->mlx_ptr, args->win_ptr);
	mlx_loop(args->mlx_ptr);
	return (0);
}
