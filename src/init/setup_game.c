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
#include <math.h>
#include <stdio.h>

static void	set_player_direction(t_args *args)
{
	args->player.player_dir.x = 0;
	args->player.player_dir.y = 0;
	if (args->game.player_direction == 'S')
	{
		args->player.player_dir.y = 1;
		args->player.orientation = 0;
	}
	else if (args->game.player_direction == 'N')
	{
		args->player.player_dir.y = -1;
		args->player.orientation = 180;
	}
	else if (args->game.player_direction == 'E')
	{
		args->player.player_dir.x = 1;
		args->player.orientation = 270;
	}
	else if (args->game.player_direction == 'W')
	{
		args->player.player_dir.x = -1;
		args->player.orientation = 90;
	}
	args->raycast.cam_plane.x = -args->player.player_dir.y;
	args->raycast.cam_plane.y = args->player.player_dir.x;
	args->player.orientation_rad = args->player.orientation * M_PI / 180;
}

static void	set_minimap_values(t_args *args)
{
	if (HEIGHT > WIDTH)
		args->minimap.max = WIDTH * 0.3;
	else																									//MINIMAP SIZE
		args->minimap.max = HEIGHT * 0.3;
	args->minimap.scale = args->minimap.max / 13;															//SCALE FACTOR (ZOOM)
	args->player.speed = (float) args->minimap.max / 120;															//PLAYER SPEED
	args->minimap.global_offset = args->minimap.max / 15;													//SPACE BETWEEN THE SCREEN BORDERS AND THE MINIMAP
	args->player.player_scaled.x = args->game.player_x * args->minimap.scale + (float) args->minimap.scale / 2;
	args->player.player_scaled.y = args->game.player_y * args->minimap.scale + (float) args->minimap.scale / 2;	//POSITION OF THE PLAYER SCALED FOR THE MINIMAP
	args->minimap.offset_x = args->player.player_scaled.x - (((float) args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);							//OFFSET BETWEEN THE SCALED POSITION AND THE MINIMAP POSITION
	args->minimap.offset_y = args->player.player_scaled.y - (((float) args->minimap.max
				- args->minimap.global_offset) / 2 + args->minimap.global_offset);
	args->minimap.draw_hitbox = false;																		//PLAYER APPEARANCE (ARROW OR HITBOX)
	set_player_direction(args);																				//PLAYER DIRECTION DEPENDING ON THE BASE ONE	
}

static void	setup_mouse(t_args *args)
{
	args->mouse.last_pos.x = 0;
	args->mouse.last_pos.y = 0;
	args->mouse.diff_pos = 0;
	args->mouse.mode = 1;
	mlx_mouse_hide(args->mlx_ptr, args->win_ptr);
	mlx_mouse_move(args->mlx_ptr, args->win_ptr, WIDTH / 2, HEIGHT / 2);
}

void	setup_game(t_args *args)
{
	setup_mouse(args);
	set_minimap_values(args);
}
