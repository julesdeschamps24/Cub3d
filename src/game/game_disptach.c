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

int	render(t_args *args)
{
//	ms_sleep(20);
	update_keys(args);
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
