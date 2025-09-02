/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:37:37 by sacgarci          #+#    #+#             */
/*   Updated: 2025/09/01 02:37:37 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"
#include "defined_values.h"
#include "cub3d.h"
#include <math.h>
#include <stdio.h>

static void	init_ray_dist_and_step(t_args *args,
		t_2_vectors *step, t_2_vectors map_tile)
{
	if (args->raycast.ray_dir.x < 0)
	{
		args->raycast.side_dist.x = (args->raycast.player_on_map.x
				- map_tile.x) * args->raycast.delta_dist.x;
		step->x = -1;
	}
	else
	{
		args->raycast.side_dist.x = (map_tile.x + 1
				- args->raycast.player_on_map.x) * args->raycast.delta_dist.x;
		step->x = 1;
	}
	if (args->raycast.ray_dir.y < 0)
	{
		args->raycast.side_dist.y = (args->raycast.player_on_map.y
				- map_tile.y) * args->raycast.delta_dist.y;
		step->y = -1;
	}
	else
	{
		args->raycast.side_dist.y = (map_tile.y + 1
				- args->raycast.player_on_map.y) * args->raycast.delta_dist.y;
		step->y = 1;
	}
}

void	raycasting(t_args *args)
{
	float		x_cam_plane;
	t_2_vectors	map_tile;
	t_2_vectors	step;

	args->raycast.curr_x = 0;
	args->raycast.player_on_map.x
		= args->player.player_scaled.x / args->minimap.scale;
	args->raycast.player_on_map.y
		= args->player.player_scaled.y / args->minimap.scale;
	map_tile.x = (int) args->raycast.player_on_map.x;
	map_tile.y = (int) args->raycast.player_on_map.y;
	while (args->raycast.curr_x < WIDTH)
	{
		x_cam_plane = 2 * args->raycast.curr_x / (float) WIDTH - 1;
		args->raycast.ray_dir.x = args->player.player_dir.x
			+ args->raycast.cam_plane.x * x_cam_plane;
		args->raycast.ray_dir.y = args->player.player_dir.y
			+ args->raycast.cam_plane.y * x_cam_plane;
		args->raycast.delta_dist.x = fabs(1 / args->raycast.ray_dir.x);
		args->raycast.delta_dist.y = fabs(1 / args->raycast.ray_dir.y);
		init_ray_dist_and_step(args, &step, map_tile);
		cast_ray(args, map_tile, step);
		++args->raycast.curr_x;
	}
}
