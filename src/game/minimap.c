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

#include "mlx_manager.h"
#include "struct.h"
#include <stdio.h>

static bool	is_inbounds(int x, int y, t_args *args)
{
	if (x > args->minimap.global_offset && x < args->minimap.max
		&& y > args->minimap.global_offset && y < args->minimap.max)
		return (true);
	return (false);
}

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
			pixel_put_custom(x, y, &args->render, 0x808080);
			++x;
		}
		++y;
	}
}

static void	draw_minimap_entity(t_args *args, int x, int y, unsigned int color)
{
	int	scaled_x;
	int	scaled_y;

	scaled_y = (y * args->minimap.scale) + args->minimap.scale / 4 - args->minimap.offset_y;
	scaled_x = (x * args->minimap.scale) + args->minimap.scale / 4 - args->minimap.offset_x;
	y = 0;
	while (y < args->minimap.scale / 2)
	{
		x = 0;
		while (x < args->minimap.scale / 2)
		{
			if (is_inbounds(scaled_x + x, scaled_y + y, args))
				pixel_put_custom(scaled_x + x, scaled_y + y,
					&args->render, color);
			++x;
		}
		++y;
	}
}

static void	draw_minimap_square(t_args *args, int x, int y, unsigned int color)
{
	int	scaled_x;
	int	scaled_y;

	scaled_y = (y * args->minimap.scale) - args->minimap.offset_y;
	scaled_x = (x * args->minimap.scale) - args->minimap.offset_x;
	y = 0;
	while (y < args->minimap.scale)
	{
		x = 0;
		while (x < args->minimap.scale)
		{
			if (is_inbounds(scaled_x + x, scaled_y + y, args))
				pixel_put_custom(scaled_x + x, scaled_y + y,
					&args->render, color);
			++x;
		}
		++y;
	}
}

int	draw_minimap(t_args *args)
{
	int	y;
	int	x;
	static bool first_draw = true;

	draw_background(args);
	y = 0;
	while (args->game.map[y])
	{
		x = 0;
		while (args->game.map[y][x])
		{	
			if (args->game.map[y][x] == '1')
				draw_minimap_square(args, x, y, 0xFFFFFF);
			else if (args->game.map[y][x] == '2')
				draw_minimap_square(args, x, y, 0xAAFFAA);
			else if (args->game.map[y][x] == '3')
			{
				draw_minimap_entity(args, x, y, 0xAAAAFF);
				if(first_draw == true)
					args->surfaces.enemie.total_sprites++;
			}
			++x;
		}
		++y;
	}
	first_draw = false;
	return (0);
}
