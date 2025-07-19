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

static void	move_player(t_args *args, char direction)
{
	if (direction == 'w')
		args->minimap.scaled_player_y -= 3;
	else if (direction == 's')
		args->minimap.scaled_player_y += 3;
	else if (direction == 'a')
		args->minimap.scaled_player_x -= 3;
	else if (direction == 'd')
		args->minimap.scaled_player_x += 3;
	args->minimap.offset_x = args->minimap.scaled_player_x - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
	args->minimap.offset_y = args->minimap.scaled_player_y - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_y, player_y : %d %d\n", args->minimap.offset_y, args->minimap.scaled_player_y);
}

int	process_keys(int keycode, t_args *args)
{
	if (keycode == ECHAP)
		end_game(args);
	if(keycode == 'w' || keycode == 's' || keycode == 'a' || keycode == 'd')
		move_player(args, keycode);
	return (0);
}
