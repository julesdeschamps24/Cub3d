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
#include <stdio.h>

void	move_player(t_args *args, int radius_from_up, int speed)
{
	int		orientation;
	float	rest;

	orientation = (360 + args->minimap.orientation + radius_from_up) % 360;
	rest = orientation;
	if (orientation >= 270)
	{
		rest = (int) rest % 270;
		args->minimap.scaled_player_y += speed * (90 - rest) / 90;
		args->minimap.scaled_player_x -= speed * rest / 90;
	}
	else if (orientation >= 180)
	{
		rest = (int) rest % 180;
		args->minimap.scaled_player_x += speed * (90 - rest) / 90;
		args->minimap.scaled_player_y += speed * rest / 90;
	}
	else if (orientation >= 90)
	{
		rest = (int) rest % 90;
		args->minimap.scaled_player_y -= speed * (90 - rest) / 90;
		args->minimap.scaled_player_x += speed * rest / 90;
	}
	else
	{
		args->minimap.scaled_player_x -= speed * (90 - rest) / 90;
		args->minimap.scaled_player_y -= speed * rest / 90;
	}
	args->minimap.offset_x = (int) args->minimap.scaled_player_x - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
	args->minimap.offset_y = (int) args->minimap.scaled_player_y - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_y, player_y : %d %f\n", args->minimap.offset_y, args->minimap.scaled_player_y);
}
