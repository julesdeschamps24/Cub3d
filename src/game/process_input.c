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

void	move_player(t_args *args, int radius_from_up, int speed)
{
	int		orientation;
	int		offset_tmp;
	float	rest;
	float	cross_product_1;
	float	cross_product_2;
	float	points_to_check_x[3];
	float	points_to_check_y[3];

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
		points_to_check_x[0] = (args->minimap.scaled_player_x + cross_product_1 + (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	else
		points_to_check_x[0] = (args->minimap.scaled_player_x + cross_product_1 - (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	points_to_check_y[0] = (args->minimap.scaled_player_y - (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	points_to_check_y[1] = (args->minimap.scaled_player_y + (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	points_to_check_y[2] = args->minimap.scaled_player_y / args->minimap.scale;
//	printf("%c %c %c\n", args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]], args->game.map[(int)points_to_check_y[1]][(int)points_to_check_x[0]], args->game.map[(int)points_to_check_y[2]][(int)points_to_check_x[0]]);
	if (args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]] != '1'
		&& args->game.map[(int)points_to_check_y[1]][(int)points_to_check_x[0]] != '1'
		&& args->game.map[(int)points_to_check_y[2]][(int)points_to_check_x[0]] != '1')
	{
		args->minimap.scaled_player_x += cross_product_1;
		args->minimap.offset_x = offset_tmp;
	}
	offset_tmp = (int) args->minimap.scaled_player_y + cross_product_2 - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	if (cross_product_2 >= 0)
		points_to_check_y[0] = (args->minimap.scaled_player_y + cross_product_2 + (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	else
		points_to_check_y[0] = (args->minimap.scaled_player_y + cross_product_2 - (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	points_to_check_x[0] = (args->minimap.scaled_player_x - (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	points_to_check_x[1] = (args->minimap.scaled_player_x + (args->minimap.scale / 6 - 1)) / args->minimap.scale;
	points_to_check_x[2] = args->minimap.scaled_player_x / args->minimap.scale;
//	printf("%c %c %c\n", args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]], args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[1]], args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[2]]);
	if (args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]] != '1'
		&& args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[1]] != '1'
		&& args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[2]] != '1')
	{
		args->minimap.scaled_player_y += cross_product_2;
		args->minimap.offset_y = offset_tmp;
	}
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
//	printf("offset_y, player_y : %d %f\n", args->minimap.offset_y, args->minimap.scaled_player_y);
}
