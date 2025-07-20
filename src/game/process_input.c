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

static void	move_player(t_args *args, int radius_from_up)
{
	int		orientation;
	float	rest;

	orientation = (360 + args->minimap.orientation + radius_from_up) % 360;
	rest = orientation;
	if (orientation >= 270)
	{
		rest = (int) rest % 270;
		args->minimap.scaled_player_y += 4 * (90 - rest) / 90;
		args->minimap.scaled_player_x -= 4 * rest / 90;
	}
	else if (orientation >= 180)
	{
		rest = (int) rest % 180;
		args->minimap.scaled_player_x += 4 * (90 - rest) / 90;
		args->minimap.scaled_player_y += 4 * rest / 90;
	}
	else if (orientation >= 90)
	{
		rest = (int) rest % 90;
		args->minimap.scaled_player_y -= 4 * (90 - rest) / 90;
		args->minimap.scaled_player_x += 4 * rest / 90;
	}
	else
	{
		args->minimap.scaled_player_x -= 4 * (90 - rest) / 90;
		args->minimap.scaled_player_y -= 4 * rest / 90;
	}
	args->minimap.offset_x = (int) args->minimap.scaled_player_x - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
	args->minimap.offset_y = (int) args->minimap.scaled_player_y - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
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
