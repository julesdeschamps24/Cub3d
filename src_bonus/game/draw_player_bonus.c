/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 20:36:59 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 17:39:34 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "mlx_manager_bonus.h"
#include <math.h>

static void	draw_arrow_part(t_2_vectors points, int width, t_args *args,
		unsigned int color)
{
	int			i;
	int			j;
	t_2_vectors	origin;
	t_2_vectors	new_dir;

	origin.x = args->player.player_scaled.x - args->minimap.offset_x;
	origin.y = args->player.player_scaled.y - args->minimap.offset_y;
	new_dir.x = args->player.player_dir.y;
	new_dir.y = -args->player.player_dir.x;
	i = 0;
	while (i <= width)
	{
		j = 0;
		while (j <= width)
		{
			pixel_put_custom(points.x + (new_dir.x * j) + origin.x, points.y
				+ (new_dir.y * j) + origin.y, &args->render, color);
			++j;
		}
		points.y -= args->player.player_dir.y;
		points.x -= args->player.player_dir.x;
		++i;
	}
}

static bool	is_in_arrow(int x, int y)
{
	if ((y <= 0 && (x == -2 || x == 2)) || (y != -3 && y <= 2 && (x == -1
				|| x == 1)) || (y >= -1 && x == 0))
		return (true);
	return (false);
}

static void	draw_arrow(t_args *args, float cos_val, float sin_val,
		int pixel_width)
{
	int			y;
	int			x;
	t_2_vectors	points;

	y = -3;
	while (y < 4)
	{
		x = -2;
		while (x < 3)
		{
			if (is_in_arrow(x, y))
			{
				points.x = cos_val * (x * pixel_width - pixel_width * 0.5)
					- sin_val * (y * pixel_width - pixel_width * 0.5);
				points.y = cos_val * (y * pixel_width - pixel_width * 0.5)
					+ sin_val * (x * pixel_width - pixel_width * 0.5);
				if (x > 0 || (x == 0 && y < 0))
					draw_arrow_part(points, pixel_width, args, 0xFF0000);
				else
					draw_arrow_part(points, pixel_width, args, 0xAA0020);
			}
			++x;
		}
		++y;
	}
}

static void	draw_arrow_initialisation(t_args *args)
{
	int		pixel_width;
	float	cos_val;
	float	sin_val;

	cos_val = cos(args->player.orientation_rad);
	sin_val = sin(args->player.orientation_rad);
	pixel_width = args->minimap.scale * 0.1f;
	if (!pixel_width)
		pixel_width = 1;
	draw_arrow(args, cos_val, sin_val, pixel_width);
}

void	draw_player(t_args *args)
{
	int	scaled_x;
	int	scaled_y;
	int	n_y;
	int	n_x;

	if (args->minimap.draw_hitbox == false)
	{
		draw_arrow_initialisation(args);
		return ;
	}
	n_y = -1 * args->minimap.scale / 6;
	scaled_y = args->player.player_scaled.y - args->minimap.offset_y;
	scaled_x = args->player.player_scaled.x - args->minimap.offset_x;
	while (n_y < args->minimap.scale / 6)
	{
		n_x = -1 * args->minimap.scale / 6;
		while (n_x < args->minimap.scale / 6)
		{
			pixel_put_custom(scaled_x + n_x, scaled_y + n_y, &args->render,
				0xFF0000);
			++n_x;
		}
		++n_y;
	}
}
