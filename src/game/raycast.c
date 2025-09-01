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

static int	get_texture_dir(bool hit_y_side, t_2_vectors *ray_dir)
{
	if (hit_y_side == true && ray_dir->y < 0)
		return (0);
	else if (hit_y_side == true)
		return (1);
	else if (hit_y_side == false && ray_dir->x < 0)
		return (2);
	return (3);
}

static int	get_texture_x(t_args *args, float perpendicular_dist,
		bool hit_y_side, int map_tile)
{
	float	wall_x;
	int		texture_x;

	if (hit_y_side == true)
		wall_x = args->raycast.player_on_map.x + perpendicular_dist
			* args->raycast.ray_dir.x;
	else
		wall_x = args->raycast.player_on_map.y + perpendicular_dist
			* args->raycast.ray_dir.y;
	wall_x -= map_tile;
	args->raycast.curr_texture_dir
		= get_texture_dir(hit_y_side, &args->raycast.ray_dir);
	if (args->raycast.curr_texture_type == 1)
		args->raycast.curr_texture
			= &args->surfaces.cardinals[args->raycast.curr_texture_dir];
	else
		args->raycast.curr_texture = &args->surfaces.door;
	if (args->raycast.curr_texture_dir == 0
		|| args->raycast.curr_texture_dir == 3)
		texture_x = wall_x * args->raycast.curr_texture->img_w;
	else
		texture_x = args->raycast.curr_texture->img_w - wall_x
			* args->raycast.curr_texture->img_w - 1;
	return (texture_x);
}

static void	draw_stripe(t_args *args, float perpendicular_dist,
		int map_tile, bool hit_y_side)
{
	int		stripe_height;
	int		start_y;
	int		end_y;
	int		texture_x;
	float	step;

	if (args->surfaces.enemie.zbuffer)
		args->surfaces.enemie.zbuffer[args->raycast.curr_x]
			= perpendicular_dist;
	texture_x = get_texture_x(args, perpendicular_dist, hit_y_side, map_tile);
	stripe_height = (HEIGHT / perpendicular_dist);
	start_y = HEIGHT * 0.5 - stripe_height * 0.5;
	end_y = HEIGHT * 0.5 + stripe_height * 0.5;
	step = (float)args->raycast.curr_texture->img_h
		/ (float)stripe_height;
	draw_vert_line(args,
		(t_3_vectors){args->raycast.curr_x, start_y, end_y}, step, texture_x);
}

static void	send_correct_wall_info(bool hit_y_side,
		t_args *args, t_2_vectors *map_tile)
{
	if (hit_y_side)
		draw_stripe(args, args->raycast.side_dist.y
			- args->raycast.delta_dist.y, map_tile->x, hit_y_side);
	else
		draw_stripe(args, args->raycast.side_dist.x
			- args->raycast.delta_dist.x, map_tile->y, hit_y_side);
}

static void	cast_ray(t_args *args, t_2_vectors map_tile, t_2_vectors step)
{
	bool	y_side;

	args->raycast.curr_texture_type = 0;
	while (args->raycast.curr_texture_type == 0)
	{
		if (args->raycast.side_dist.x > args->raycast.side_dist.y)
		{
			args->raycast.side_dist.y += args->raycast.delta_dist.y;
			map_tile.y += step.y;
			y_side = true;
		}
		else
		{
			args->raycast.side_dist.x += args->raycast.delta_dist.x;
			map_tile.x += step.x;
			y_side = false;
		}
		if (args->game.map[(int)map_tile.y][(int)map_tile.x] == '1')
			args->raycast.curr_texture_type = 1;
		else if (args->game.map[(int)map_tile.y][(int)map_tile.x] == '2')
			args->raycast.curr_texture_type = 2;
	}
	send_correct_wall_info(y_side, args, &map_tile);
}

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
