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
#include "cub3d.h"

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

void	move_player(t_args *args, char dir, float speed)
{
	float		points_to_check_x[2];
	float		points_to_check_y[2];
	float		mid_hitbox;
	int			sign;
	t_2_vectors	actual_dir;

	sign = 1;
	mid_hitbox = (float) args->minimap.scale / 6 - 1;
	actual_dir = set_dir(&args->player.player_dir, dir);
	if (actual_dir.x < 0)
		sign = -1;
	points_to_check_x[0] = (args->player.player_scaled.x + actual_dir.x * speed + mid_hitbox * sign) / args->minimap.scale;
	points_to_check_y[0] = (args->player.player_scaled.y - mid_hitbox) / args->minimap.scale;
	points_to_check_y[1] = (args->player.player_scaled.y + mid_hitbox) / args->minimap.scale;
//	printf("%c %c %c\n", args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]], args->game.map[(int)points_to_check_y[1]][(int)points_to_check_x[0]], args->game.map[(int)points_to_check_y[2]][(int)points_to_check_x[0]]);
	if (args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]] != '1'
		&& args->game.map[(int)points_to_check_y[1]][(int)points_to_check_x[0]] != '1'
		&& args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]] != '2'
		&& args->game.map[(int)points_to_check_y[1]][(int)points_to_check_x[0]] != '2')
	{
		args->player.player_scaled.x += actual_dir.x * speed;
		args->minimap.offset_x = args->player.player_scaled.x - (((float)args->minimap.max - args->minimap.global_offset) / 2 + args->minimap.global_offset);
	}
	sign = 1;
	if (actual_dir.y < 0)
		sign = -1;
	points_to_check_y[0] = (args->player.player_scaled.y + actual_dir.y * speed + mid_hitbox * sign) / args->minimap.scale;
	points_to_check_x[0] = (args->player.player_scaled.x - mid_hitbox) / args->minimap.scale;
	points_to_check_x[1] = (args->player.player_scaled.x + mid_hitbox) / args->minimap.scale;
//	printf("%c %c %c\n", args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]], args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[1]], args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[2]]);
	if (args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]] != '1'
		&& args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[1]] != '1'
		&& args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[0]] != '2'
		&& args->game.map[(int)points_to_check_y[0]][(int)points_to_check_x[1]] != '2')
	{
		args->player.player_scaled.y += actual_dir.y * speed;
		args->minimap.offset_y = args->player.player_scaled.y - (((float)args->minimap.max - args->minimap.global_offset) / 2 + args->minimap.global_offset);
	}
//	printf("offset_x, player_x : %d %d\n", args->minimap.offset_x, args->minimap.scaled_player_x);
//	printf("offset_y, player_y : %d %f\n", args->minimap.offset_y, args->minimap.scaled_player_y);
}
