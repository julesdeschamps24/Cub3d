/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 00:12:52 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/20 00:12:52 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"
#include "defined_values.h"

static void	set_minimap_values(t_args *args)
{
	if (HEIGHT > WIDTH)
		args->minimap.max = WIDTH * 0.3;
	else																									//MINIMAP SIZE
		args->minimap.max = HEIGHT * 0.3;
	args->minimap.scale = args->minimap.max / 13;															//SCALE FACTOR (ZOOM)
	args->minimap.speed = args->minimap.max / 100;															//PLAYER SPEED
	args->minimap.global_offset = args->minimap.max / 15;													//SPACE BETWEEN THE SCREEN BORDERS AND THE MINIMAP
	args->minimap.scaled_player_x = args->game.player_x * args->minimap.scale + args->minimap.scale / 2;
	args->minimap.scaled_player_y = args->game.player_y * args->minimap.scale + args->minimap.scale / 2;	//POSITION OF THE PLAYER SCALED FOR THE MINIMAP
	args->minimap.offset_x = args->minimap.scaled_player_x - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);							//OFFSET BETWEEN THE SCALED POSITION AND THE MINIMAP POSITION
	args->minimap.offset_y = args->minimap.scaled_player_y - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	args->minimap.draw_hitbox = false;																		//PLAYER APPEARANCE (ARROW OR HITBOX)
	if (args->game.player_direction == 'S')
		args->minimap.orientation = 270;
	else if (args->game.player_direction == 'N')
		args->minimap.orientation = 90;																		//CHOSEN STARTING DIRECTION FOR THE PLAYER
	else if (args->game.player_direction == 'E')
		args->minimap.orientation = 180;
	else if (args->game.player_direction == 'W')
		args->minimap.orientation = 0;
}

void	setup_game(t_args *args)
{
	set_minimap_values(args);
}
