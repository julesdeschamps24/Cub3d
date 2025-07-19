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

#include "mlx.h"
#include "struct.h"
#include "defined_values.h"
#include "cub3d.h"
#include <stdbool.h>
#include <unistd.h>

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
	if (x > args->minimap.global_offset
		&& x < args->minimap.max
		&& y > args->minimap.global_offset
		&& y < args->minimap.max)
		return (true);
	return (false);
}

static void	draw_player(int x, int y, t_args *args)
{
	int	scaled_x;
	int	scaled_y;
	int	n_y;
	int	n_x;

	n_y = 0;
	scaled_y = (args->game.player_y * args->minimap.scale) - args->minimap.offset_y;
	scaled_x = (args->game.player_x * args->minimap.scale) - args->minimap.offset_x;
	while (n_y < args->minimap.scale / 3)
	{
		n_x = 0;
		while (n_x < args->minimap.scale / 3)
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

static void	set_values(t_args *args)
{
	if (HEIGHT > WIDTH)
		args->minimap.max = WIDTH / 4;
	else
		args->minimap.max = HEIGHT / 4;
	// printf("max : %d\n", args->minimap.max);
	args->minimap.scale = args->minimap.max / 15;
	// printf("scale : %d\n", args->minimap.scale);
	args->minimap.global_offset = args->minimap.max / 15;
	// printf("global_offset : %d\n", args->minimap.global_offset);
	args->minimap.offset_x = args->game.player_x * args->minimap.scale
			- (args->minimap.max / 2 + args->minimap.global_offset);
	// printf("offset_x : %d\n", args->minimap.offset_x);
	args->minimap.offset_y = args->game.player_y * args->minimap.scale
			- (args->minimap.max / 2 + args->minimap.global_offset);
	// printf("offset_y : %d\n", args->minimap.offset_y);
}

int	draw_minimap(t_args *args)
{
	int	y;
	int	x;

	set_values(args);
	draw_background(args);
	y = 0;
	while (args->game.map[y])
	{
		x = 0;
		while (args->game.map[y][x])
		{
			if (args->game.map[y][x] == 'S'
					|| args->game.map[y][x] == 'N'
					|| args->game.map[y][x] == 'W'
					|| args->game.map[y][x] == 'E')
				draw_player(x, y, args);
			else if (args->game.map[y][x] != ' ')
				draw_tile(x, y, args->game.map[y][x], args);
			++x;
		}
		++y;
	}
	return (0);
}
