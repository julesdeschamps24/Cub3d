/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_disptach_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 09:08:52 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 17:40:08 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "mlx_manager_bonus.h"
#include <sys/time.h>

long int	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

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
				- start.tv_usec) * 0.001;
		if (elapsed >= ms)
			break ;
	}
}

static int	render(t_args *args)
{
	static bool	first_loop = true;

	ms_sleep(3);
	update_keys(args);
	raycasting(args);
	if (args->surfaces.enemie.path && first_loop == false)
		render_sprites(args);
	else
		first_loop = false;
	draw_minimap(args, 0);
	draw_player(args);
	mlx_put_image_to_window(args->mlx_ptr, args->win_ptr, args->render.img, 0,
		0);
	return (0);
}

int	game_dispatch(t_args *args)
{
	mlx_loop_hook(args->mlx_ptr, render, args);
	mlx_clear_window(args->mlx_ptr, args->win_ptr);
	mlx_loop(args->mlx_ptr);
	return (0);
}
