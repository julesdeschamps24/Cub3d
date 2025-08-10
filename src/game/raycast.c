#include "struct.h"
#include "defined_values.h"
#include "cub3d.h"
#include <math.h>

static void	draw_stripe(t_args *args, float perpendicular_dist, unsigned int color, int stripe_x)
{
	int	stripe_height;
	int	start_y;
	int	end_y;

	stripe_height = (HEIGHT / perpendicular_dist);
	start_y = HEIGHT * 0.5 - stripe_height * 0.5;
	end_y = HEIGHT * 0.5 + stripe_height * 0.5;
	draw_vert_line(args, (t_3_vectors){stripe_x, start_y, end_y}, color);
}

static void	cast_ray(t_args *args, t_2_vectors map_tile, t_2_vectors step, int stripe_x)
{
	bool	hit_wall;
	bool	y_side;

	hit_wall = false;
	while (hit_wall == false)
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
			hit_wall = true;
	}
	if (y_side == true)
		draw_stripe(args, args->raycast.side_dist.y - args->raycast.delta_dist.y, 0x990000, stripe_x);
	else
		draw_stripe(args, args->raycast.side_dist.x - args->raycast.delta_dist.x, 0x000099, stripe_x);
}

static void	init_ray_dist_and_step(t_args *args, t_2_vectors *step , t_2_vectors player, t_2_vectors map_tile)
{
	args->raycast.delta_dist.x = fabsf(1 / args->raycast.ray_dir.x);
	args->raycast.delta_dist.y = fabsf(1 / args->raycast.ray_dir.y);
	if (args->raycast.ray_dir.x < 0)
	{
		args->raycast.side_dist.x = (player.x - map_tile.x) * args->raycast.delta_dist.x;
		step->x = -1;
	}
	else
	{
		args->raycast.side_dist.x = (map_tile.x + 1 - player.x) * args->raycast.delta_dist.x;
		step->x = 1;
	}
	if (args->raycast.ray_dir.y < 0)
	{
		args->raycast.side_dist.y = (player.y - map_tile.y) * args->raycast.delta_dist.y;
		step->y = -1;
	}
	else
	{
		args->raycast.side_dist.y = (map_tile.y + 1 - player.y) * args->raycast.delta_dist.y;
		step->y = 1;
	}
}

void	raycasting(t_args *args)
{
	int			x;
	float		x_cam_plane;
	t_2_vectors	player_on_map;
	t_2_vectors	map_tile;
	t_2_vectors	step;

	x = 0;
	player_on_map.x = args->player.player_scaled.x / args->minimap.scale;
	player_on_map.y = args->player.player_scaled.y / args->minimap.scale;
	map_tile.x = (int) player_on_map.x;
	map_tile.y = (int) player_on_map.y;
	while (x < WIDTH)
	{
		x_cam_plane = 2 * x / (float) WIDTH - 1;
		args->raycast.ray_dir.x = args->player.player_dir.x + args->raycast.cam_plane.x * x_cam_plane;
		args->raycast.ray_dir.y = args->player.player_dir.y + args->raycast.cam_plane.y * x_cam_plane;
		init_ray_dist_and_step(args, &step, player_on_map, map_tile);
		cast_ray(args, map_tile, step, x);
		++x;
	}
}
