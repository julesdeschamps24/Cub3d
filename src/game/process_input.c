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

static bool	check_wall(t_args *args, int x, int y)
{
	unsigned int	color;

	color = get_pixel_color(x, y, &args->render[args->current_img]);
	if (color == 0xFFFFFF)
		return (true);
	return (false);
}

static void	move_player(t_args *args, int radius_from_up)
{
	int		orientation;
	float	rest;
	float	cross_product_1;
	float	cross_product_2;
	int		offset_tmp;
	int		way_to_check_x;
	int		way_to_check_y;

	orientation = (360 + args->minimap.orientation + radius_from_up) % 360;
	if (orientation >= 270)
	{
		rest = orientation % 270;
		cross_product_2 = 4 * (90 - rest) / 90;
		cross_product_1 = -4 * rest / 90;
	}
	else if (orientation >= 180)
	{
		rest = orientation % 180;
		cross_product_1 = 4 * (90 - rest) / 90;
		cross_product_2 = 4 * rest / 90;
	}
	else if (orientation >= 90)
	{
		rest = orientation % 90;
		cross_product_2 = -4 * (90 - rest) / 90;
		cross_product_1 = 4 * rest / 90;
	}
	else
	{
		rest = orientation;
		cross_product_1 = -4 * (90 - rest) / 90;
		cross_product_2 = -4 * rest / 90;
	}
	if (cross_product_1 >= 0)
		way_to_check_x = args->minimap.scale / 3;
	else
		way_to_check_x = -1 * args->minimap.scale / 3;
	if (cross_product_2 >= 0)
		way_to_check_y = args->minimap.scale / 3;
	else
		way_to_check_y = -1 * args->minimap.scale / 3;
	offset_tmp = (int) args->minimap.scaled_player_x + cross_product_1 - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	if (check_wall(args, args->minimap.scaled_player_x + cross_product_1 - offset_tmp + way_to_check_x, args->minimap.scaled_player_y - args->minimap.offset_y) == false)
	{
		args->minimap.scaled_player_x += cross_product_1;
		args->minimap.offset_x = offset_tmp;
	}
	offset_tmp = (int) args->minimap.scaled_player_y + cross_product_2 - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	if (check_wall(args, args->minimap.scaled_player_x - args->minimap.offset_x, args->minimap.scaled_player_y + cross_product_2 - offset_tmp + way_to_check_y) == false)
	{
		args->minimap.scaled_player_y += cross_product_2;
		args->minimap.offset_y = offset_tmp;
	}
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
//	printf("offset_y, player_y : %d %f\n", args->minimap.offset_y, args->minimap.scaled_player_y);
}

int	process_keys(int keycode, t_args *args)
{
	if (keycode == ECHAP)
		end_game(args);
	else if (keycode == 'w' || keycode == ARR_U)
		move_player(args, 0);
	else if (keycode == 's' || keycode == ARR_D)
		move_player(args, 180);
	else if (keycode == 'a')
		move_player(args, -90);
	else if (keycode == 'd')
		move_player(args, 90);
	else if (keycode == ARR_L)
		args->minimap.orientation = (360 + args->minimap.orientation - 6) % 360;
	else if (keycode == ARR_R)
		args->minimap.orientation = (360 + args->minimap.orientation + 6) % 360;
	return (0);
}
