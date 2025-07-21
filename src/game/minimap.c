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

static t_2_vectors	rotate_arrow(float x, float y, int theta, t_2_vectors player_pos)
{
	t_2_vectors	final_points;

	final_points.x = cosf(theta) * x - sinf(theta) * y + player_pos.x;
	final_points.y = sinf(theta) * x - cosf(theta) * y + player_pos.y;
	return (final_points);
}

void	draw_arrow(t_args *args, t_2_vectors player_pos)
{
	t_2_vectors	coords;
	int			theta;

	theta = args->minimap.orientation + 180;
	coords = rotate_arrow(-2, -3, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-2, -2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-2, -1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-2, 0, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(2, 3, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(2, 2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(2, 1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(2, 0, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(-1, -2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-1, -1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-1, 0, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-1, 1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(-1, 2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(1, -2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(1, -1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(1, 0, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(1, 1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(1, 2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(0, -1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(0, 0, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(0, 1, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0x9f0808);
	coords = rotate_arrow(0, 2, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
	coords = rotate_arrow(0, 3, theta, player_pos);
	pixel_put_custom(coords.x, coords.y, &args->render[args->current_img], 0xFF0000);
}

void	draw_player(t_args *args)
{
	int	scaled_x;
	int	scaled_y;
	int	n_y;
	int	n_x;

	if (args->minimap.draw_hitbox == false)
	{
		draw_arrow(args, (t_2_vectors){args->minimap.scaled_player_x - args->minimap.offset_x, args->minimap.scaled_player_y - args->minimap.offset_y});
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
