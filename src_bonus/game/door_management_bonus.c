/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_management_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 20:59:55 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 17:39:09 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct_bonus.h"
#include <math.h>

static void	cast_ray(t_raycasting *ray, t_2_vectors *map_tile,
		t_2_vectors *step, char **map)
{
	while (ray->side_dist.x < 2.5 || ray->side_dist.y < 2.5)
	{
		if (ray->side_dist.y < ray->side_dist.x)
		{
			ray->side_dist.y += ray->delta_dist.y;
			map_tile->y += step->y;
		}
		else
		{
			ray->side_dist.x += ray->delta_dist.x;
			map_tile->x += step->x;
		}
		if (map[(int)map_tile->y][(int)map_tile->x] == '2')
		{
			map[(int)map_tile->y][(int)map_tile->x] = '4';
			return ;
		}
		else if (map[(int)map_tile->y][(int)map_tile->x] == '4')
		{
			map[(int)map_tile->y][(int)map_tile->x] = '2';
			return ;
		}
		else if (map[(int)map_tile->y][(int)map_tile->x] != '0')
			return ;
	}
}

static void	init_ray_dist_and_step(t_raycasting *ray, t_2_vectors *step,
		t_2_vectors map_tile)
{
	if (ray->ray_dir.x < 0)
	{
		ray->side_dist.x = (ray->player_on_map.x - map_tile.x)
			* ray->delta_dist.x;
		step->x = -1;
	}
	else
	{
		ray->side_dist.x = (map_tile.x + 1 - ray->player_on_map.x)
			* ray->delta_dist.x;
		step->x = 1;
	}
	if (ray->ray_dir.y < 0)
	{
		ray->side_dist.y = (ray->player_on_map.y - map_tile.y)
			* ray->delta_dist.y;
		step->y = -1;
	}
	else
	{
		ray->side_dist.y = (map_tile.y + 1 - ray->player_on_map.y)
			* ray->delta_dist.y;
		step->y = 1;
	}
}

void	detect_door(t_args *args)
{
	t_raycasting	ray;
	t_2_vectors		map_tile;
	t_2_vectors		step;

	ray.player_on_map.x = args->player.player_scaled.x / args->minimap.scale;
	ray.player_on_map.y = args->player.player_scaled.y / args->minimap.scale;
	map_tile.y = (int)ray.player_on_map.y;
	map_tile.x = (int)ray.player_on_map.x;
	ray.ray_dir = args->player.player_dir;
	ray.delta_dist.x = fabsf(1 / ray.ray_dir.x);
	ray.delta_dist.y = fabsf(1 / ray.ray_dir.y);
	init_ray_dist_and_step(&ray, &step, map_tile);
	cast_ray(&ray, &map_tile, &step, args->game.map);
}
