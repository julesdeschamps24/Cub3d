/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacha <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 00:51:23 by sacha             #+#    #+#             */
/*   Updated: 2025/09/03 17:46:17 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct_bonus.h"
#include "cub3d_bonus.h"

static t_2_vectors	set_dir(t_2_vectors *current_dir_vector, char dir)
{
	t_2_vectors	new_dir;

	if (dir == 'N')
		return (*current_dir_vector);
	else if (dir == 'S')
	{
		new_dir.x = -current_dir_vector->x;
		new_dir.y = -current_dir_vector->y;
	}
	else if (dir == 'E')
	{
		new_dir.x = -current_dir_vector->y;
		new_dir.y = current_dir_vector->x;
	}
	else
	{
		new_dir.x = current_dir_vector->y;
		new_dir.y = -current_dir_vector->x;
	}
	return (new_dir);
}

static bool	is_wall_x(t_args *args, float points_to_check[3])
{
	return (args->game.map
		[(int)points_to_check[1]][(int)points_to_check[0]] != '1'
		&& args->game.map
		[(int)points_to_check[2]][(int)points_to_check[0]] != '1'
		&& args->game.map
		[(int)points_to_check[1]][(int)points_to_check[0]] != '2'
		&& args->game.map
		[(int)points_to_check[2]][(int)points_to_check[0]] != '2');
}

static bool	is_wall_y(t_args *args, float points_to_check[3])
{
	return (args->game.map
		[(int)points_to_check[0]][(int)points_to_check[1]] != '1'
		&& args->game.map
		[(int)points_to_check[0]][(int)points_to_check[2]] != '1'
		&& args->game.map
		[(int)points_to_check[0]][(int)points_to_check[1]] != '2'
		&& args->game.map
		[(int)points_to_check[0]][(int)points_to_check[2]] != '2');
}

static bool	hitbox_check(t_args *args, float speed,
	float actual_dir, t_3_vectors player_scaled)
{
	int		sign;
	float	points_to_check[3];
	float	mid_hitbox;

	mid_hitbox = (float) args->minimap.scale / 6 - 1;
	sign = 1;
	if (actual_dir < 0)
		sign = -1;
	points_to_check[0] = (player_scaled.x + actual_dir * speed
			+ mid_hitbox * sign) / args->minimap.scale;
	points_to_check[1] = (player_scaled.y - mid_hitbox) / args->minimap.scale;
	points_to_check[2] = (player_scaled.z + mid_hitbox) / args->minimap.scale;
	if (player_scaled.x == args->player.player_scaled.x)
	{
		if (is_wall_x(args, points_to_check))
			return (false);
	}
	else
	{
		if (is_wall_y(args, points_to_check))
			return (false);
	}
	return (true);
}

void	move_player(t_args *args, char dir, float speed)
{
	t_2_vectors	actual_dir;

	actual_dir = set_dir(&args->player.player_dir, dir);
	if (!hitbox_check(args, speed, actual_dir.x,
			(t_3_vectors){args->player.player_scaled.x,
			args->player.player_scaled.y, args->player.player_scaled.y}))
	{
		args->player.player_scaled.x += actual_dir.x * speed;
		args->minimap.offset_x = args->player.player_scaled.x
			- (((float)args->minimap.max - args->minimap.global_offset)
				/ 2 + args->minimap.global_offset);
	}
	if (!hitbox_check(args, speed, actual_dir.y,
			(t_3_vectors){args->player.player_scaled.y,
			args->player.player_scaled.x, args->player.player_scaled.x}))
	{
		args->player.player_scaled.y += actual_dir.y * speed;
		args->minimap.offset_y = args->player.player_scaled.y
			- (((float)args->minimap.max - args->minimap.global_offset)
				/ 2 + args->minimap.global_offset);
	}
}
