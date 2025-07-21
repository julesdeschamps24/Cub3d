/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_input.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacha <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 00:51:23 by sacha             #+#    #+#             */
/*   Updated: 2025/07/04 01:12:39 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"
#include "defined_values.h"
#include "cub3d.h"
#include "mlx_manager.h"
#include <stdio.h>

static bool	check_wall(t_args *args, int x, int y)
{
	unsigned int	color;

	color = get_pixel_color(x, y, &args->render[args->current_img]);
	printf("%x\n", color);
	if (color == 0xFFFFFF)
		return (true);
	return (false);
}

void	move_player(t_args *args, int radius_from_up, int speed)
{
	int		orientation;
	float	rest;
	float	cross_product_1;
	float	cross_product_2;
	int		offset_tmp;
	float	points_to_check_x[2];
	float	points_to_check_y[2];

	orientation = (360 + args->minimap.orientation + radius_from_up) % 360;
	if (orientation >= 270)
	{
		rest = orientation % 270;
		cross_product_2 = speed * (90 - rest) / 90;
		cross_product_1 = -1 * speed * rest / 90;
	}
	else if (orientation >= 180)
	{
		rest = orientation % 180;
		cross_product_1 = speed * (90 - rest) / 90;
		cross_product_2 = speed * rest / 90;
	}
	else if (orientation >= 90)
	{
		rest = orientation % 90;
		cross_product_2 = -1 * speed * (90 - rest) / 90;
		cross_product_1 = speed * rest / 90;
	}
	else
	{
		rest = orientation;
		cross_product_1 = -1 * speed * (90 - rest) / 90;
		cross_product_2 = -1 * speed * rest / 90;
	}
	offset_tmp = (int) args->minimap.scaled_player_x + cross_product_1 - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	if (cross_product_1 >= 0)
		points_to_check_x[0] = args->minimap.scaled_player_x + cross_product_1 - offset_tmp + (args->minimap.scale / 6 + 1);
	else
		points_to_check_x[0] = args->minimap.scaled_player_x + cross_product_1 - offset_tmp - (args->minimap.scale / 6 + 1);
	points_to_check_y[0] = args->minimap.scaled_player_y - args->minimap.offset_y - (args->minimap.scale / 6 - 1);
	points_to_check_y[1] = args->minimap.scaled_player_y - args->minimap.offset_y + (args->minimap.scale / 6 - 1);
	if (check_wall(args, points_to_check_x[0], points_to_check_y[0]) == false 
		&& check_wall(args, points_to_check_x[0], points_to_check_y[1]) == false)
	{
		args->minimap.scaled_player_x += cross_product_1;
		args->minimap.offset_x = offset_tmp;
	}
	offset_tmp = (int) args->minimap.scaled_player_y + cross_product_2 - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	if (cross_product_2 >= 0)
		points_to_check_y[0] = args->minimap.scaled_player_y + cross_product_2 - offset_tmp + (args->minimap.scale / 6 + 1);
	else
		points_to_check_y[0] = args->minimap.scaled_player_y + cross_product_2 - offset_tmp - (args->minimap.scale / 6 + 1);
	points_to_check_x[0] = args->minimap.scaled_player_x - args->minimap.offset_x - (args->minimap.scale / 6 - 1);
	points_to_check_x[1] = args->minimap.scaled_player_x - args->minimap.offset_x + (args->minimap.scale / 6 - 1);
	if (check_wall(args, points_to_check_x[0], points_to_check_y[0]) == false 
		&& check_wall(args, points_to_check_x[1], points_to_check_y[0]) == false)
	{
		args->minimap.scaled_player_y += cross_product_2;
		args->minimap.offset_y = offset_tmp;
	}
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
//	printf("offset_y, player_y : %d %f\n", args->minimap.offset_y, args->minimap.scaled_player_y);
}
