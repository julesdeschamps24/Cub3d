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

#include "mlx_manager.h"
#include "raycasting.h"
#include "struct.h"

static void	get_cross_products(float rest, float *cp_1, float *cp_2)
{
	if (rest >= 270)
	{
		rest = (int)rest % 270;
		*cp_2 = (90 - rest) / 90;
		*cp_1 = -1 * rest / 90;
	}
	else if (rest >= 180)
	{
		rest = (int)rest % 180;
		*cp_1 = (90 - rest) / 90;
		*cp_2 = rest / 90;
	}
	else if (rest >= 90)
	{
		rest = (int)rest % 90;
		*cp_2 = -1 * (90 - rest) / 90;
		*cp_1 = rest / 90;
	}
	else
	{
		*cp_1 = -1 * (90 - rest) / 90;
		*cp_2 = -1 * rest / 90;
	}
}

static void	move_rays(t_args *args, float *y, float *x, int radius_from_base)
{
	float	rest;
	float	cross_product_1;
	float	cross_product_2;

	rest = (360 + args->minimap.orientation + radius_from_base) % 360;
	get_cross_products(rest, &cross_product_1, &cross_product_2);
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
