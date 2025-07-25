/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 23:31:23 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/17 23:31:23 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "defined_values.h"
#include "mlx.h"
#include "mlx_manager.h"
#include "struct.h"
#include <math.h>

static void	draw_background(t_args *args)
{
	int	x;
	int	y;

	y = args->minimap.global_offset;
	while (y < args->minimap.max)
	{
		x = args->minimap.global_offset;
		while (x < args->minimap.max)
		{
			pixel_put_custom(x, y, &args->render[args->current_img], 0x808080);
			++x;
		}
		++y;
	}
}

static bool	is_inbounds(int x, int y, t_args *args)
{
	if (x > args->minimap.global_offset && x < args->minimap.max
		&& y > args->minimap.global_offset && y < args->minimap.max)
		return (true);
	return (false);
}

t_2_vectors	rotate_2d(float x, float y, float theta)
{
	t_2_vectors	final_points;
	float		cos_res;
	float		sin_res;

	cos_res = cosf(theta);
	sin_res = sinf(theta);
	final_points.x = cos_res * x - sin_res * y;
	final_points.y = sin_res * x + cos_res * y;
	return (final_points);
}

void	draw_square(t_2_vectors points, float theta, int width, t_args *args, unsigned int color)
{
	int	x;
	int	y;
	t_2_vectors	origin;
	t_2_vectors	final_points;

	origin.x = args->minimap.scaled_player_x - args->minimap.offset_x;
	origin.y = args->minimap.scaled_player_y - args->minimap.offset_y;
	y = 0;
	while (y <= width)
	{
		x = 0;
		while (x <= width)
		{
			final_points = rotate_2d(points.x + x, points.y + y, theta);
			pixel_put_custom(final_points.x + origin.x, final_points.y + origin.y, &args->render[args->current_img], color);
			++x;
		}
		++y;
	}
}

void	draw_arrow(t_args *args, float theta)
{
	int			pixel_width;
	int			y;
	int			x;

	y = -3;
	pixel_width = roundf(args->minimap.scale * 0.1f);
	if (!pixel_width)
		pixel_width = 1;
	while (y < 4)
	{
		x = -2;
		while (x < 3)
		{
			if ((y <= 0 && (x == -2 || x == 2))
				|| (y != -3 && y <= 2 && (x == -1 || x == 1))
				|| (y <= 3 && y >= -1 && x == 0))
			{
				if (x > 0 || (x == 0 && y < 0))
					draw_square((t_2_vectors){x * pixel_width - pixel_width * 0.5, y * pixel_width - pixel_width * 0.5}, theta, pixel_width, args, 0xFF0000);
				else	
					draw_square((t_2_vectors){x * pixel_width - pixel_width * 0.5, y * pixel_width - pixel_width * 0.5}, theta, pixel_width, args, 0xAA0020);
			}
			++x;
		}
		++y;
	}
}

void	draw_player(t_args *args)
{
	int	scaled_x;
	int	scaled_y;
	int	n_y;
	int	n_x;

	if (args->minimap.draw_hitbox == false)
	{
		draw_arrow(args, ((args->minimap.orientation + 90) % 360) * M_PI / 180);
		return ;
	}
	n_y = -1 * args->minimap.scale / 6;
	scaled_y = args->minimap.scaled_player_y - args->minimap.offset_y;
	scaled_x = args->minimap.scaled_player_x - args->minimap.offset_x;
	while (n_y < args->minimap.scale / 6)
	{
		n_x = -1 * args->minimap.scale / 6;
		while (n_x < args->minimap.scale / 6)
		{
			if (is_inbounds(scaled_x, scaled_y, args))
				pixel_put_custom(scaled_x + n_x, scaled_y + n_y,
					&args->render[args->current_img], 0xFF0000);
			++n_x;
		}
		++n_y;
	}
}

static int	draw_correct_color(char c)
{
	if (c == '1')
		return (0xFFFFFF);
	else if (c == '2')
		return (0x0000FF);
	else if (c == '3')
		return (0x00FF00);
	return (0x808080);
}

static void	draw_tile(int x, int y, char c, t_args *args)
{
	int	scaled_x;
	int	scaled_y;
	int	n_y;
	int	n_x;
	int	color;

	color = draw_correct_color(c);
	if (color == 0x808080)
		return ;
	n_y = 0;
	scaled_y = (y * args->minimap.scale) - args->minimap.offset_y;
	scaled_x = (x * args->minimap.scale) - args->minimap.offset_x;
	while (n_y < args->minimap.scale)
	{
		n_x = 0;
		while (n_x < args->minimap.scale)
		{
			if (is_inbounds(scaled_x + n_x, scaled_y + n_y, args))
				pixel_put_custom(scaled_x + n_x, scaled_y + n_y,
					&args->render[args->current_img], color);
			++n_x;
		}
		++n_y;
	}
}

int	draw_minimap(t_args *args)
{
	int	y;
	int	x;

	draw_background(args);
	y = 0;
	while (args->game.map[y])
	{
		x = 0;
		while (args->game.map[y][x])
		{
			if (args->game.map[y][x] != ' ')
				draw_tile(x, y, args->game.map[y][x], args);
			++x;
		}
		++y;
	}
	return (0);
}
