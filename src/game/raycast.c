/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 10:06:17 by judescha          #+#    #+#             */
/*   Updated: 2025/07/20 10:06:18 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "stdbool.h"
#include "struct.h"
#include <stdio.h>
#include <unistd.h>

bool	is_in_corner(t_args *args, unsigned int *corner, int x, int y)
{
	if ((corner[NORTH] == 0xFFFFFF || corner[NORTH] == 0x000000)
		&& (corner[WEST] == 0xFFFFFF || corner[WEST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	else if ((corner[NORTH] == 0xFFFFFF || corner[NORTH] == 0x000000)
		&& (corner[EST] == 0xFFFFFF || corner[EST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	else if ((corner[SOUTH] == 0xFFFFFF || corner[SOUTH] == 0x000000)
		&& (corner[WEST] == 0xFFFFFF || corner[WEST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	else if ((corner[SOUTH] == 0xFFFFFF || corner[SOUTH] == 0x000000)
		&& (corner[EST] == 0xFFFFFF || corner[EST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	return (false);
}

static bool	is_wall(t_args *args, int x, int y)
{
	unsigned int	color;
	unsigned int	corner[4];

	color = get_pixel_color(x, y, &args->render[args->current_img]);
	if (color == 0xFFFFFF || color == 0x000000)
		return (true);
	corner[NORTH] = get_pixel_color(x, (y - 1),
			&args->render[args->current_img]);
	corner[SOUTH] = get_pixel_color(x, (y + 1),
			&args->render[args->current_img]);
	corner[EST] = get_pixel_color((x + 1), y, &args->render[args->current_img]);
	corner[WEST] = get_pixel_color((x - 1), y,
			&args->render[args->current_img]);
	return (is_in_corner(args, corner, x, y));
}

static void	move_rays(t_args *args, float *y, float *x, int radius_from_base)
{
	float	rest;
	float	cross_product_1;
	float	cross_product_2;

	rest = (360 + args->minimap.orientation + radius_from_base) % 360;
	if (rest >= 270)
	{
		rest = (int)rest % 270;
		cross_product_2 = (90 - rest) / 90;
		cross_product_1 = -1 * rest / 90;
	}
	else if (rest >= 180)
	{
		rest = (int)rest % 180;
		cross_product_1 = (90 - rest) / 90;
		cross_product_2 = rest / 90;
	}
	else if (rest >= 90)
	{
		rest = (int)rest % 90;
		cross_product_2 = -1 * (90 - rest) / 90;
		cross_product_1 = rest / 90;
	}
	else
	{
		cross_product_1 = -1 * (90 - rest) / 90;
		cross_product_2 = -1 * rest / 90;
	}
	while (true)
	{
		*x += cross_product_1;
		*y += cross_product_2;
		if (is_wall(args, (int)*x, (int)*y) == true)
			break ;
		pixel_put_custom(*x, *y, &args->render[0], 0x33EEFF);
	}
}
void	draw_rays(t_args *args, int nb_rays)
{
	float	x;
	float	y;
	int		i;

	i = 0;
	while (i < nb_rays)
	{
		y = args->minimap.scaled_player_y - args->minimap.offset_y;
		x = args->minimap.scaled_player_x - args->minimap.offset_x;
		move_rays(args, &y, &x, (i - nb_rays / 2));
		i++;
	}
}
