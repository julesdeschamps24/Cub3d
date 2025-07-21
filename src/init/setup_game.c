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
		args->minimap.max = WIDTH / 2;
	else
		args->minimap.max = HEIGHT / 2;
//	printf("max : %d\n", args->minimap.max);
	args->minimap.scale = args->minimap.max / 15;
//	printf("scale : %d\n", args->minimap.scale);
	args->minimap.global_offset = args->minimap.max / 15;
//	printf("global_offset : %d\n", args->minimap.global_offset);
	args->minimap.scaled_player_x = args->game.player_x * args->minimap.scale + args->minimap.scale / 2;
	args->minimap.scaled_player_y = args->game.player_y * args->minimap.scale + args->minimap.scale / 2;
	args->minimap.offset_x = args->minimap.scaled_player_x - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("middle : %d\n", (args->minimap.max - args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
	args->minimap.offset_y = args->minimap.scaled_player_y - ((args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
//	printf("offset_y, player_y : %d %d\n", args->minimap.offset_y, args->game.player_y);
	args->minimap.draw_hitbox = false;
	if (args->game.player_direction == 'S')
		args->minimap.orientation = 270;
	else if (args->game.player_direction == 'N')
		args->minimap.orientation = 90;
	else if (args->game.player_direction == 'E')
		args->minimap.orientation = 180;
	else if (args->game.player_direction == 'W')
		args->minimap.orientation = 0;
}

void	setup_game(t_args *args)
{
	set_minimap_values(args);
}
