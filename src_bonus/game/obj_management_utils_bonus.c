/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_management_utils_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 02:08:48 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 17:47:32 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "defined_values_bonus.h"

static int	check_limits(t_sprite_proj *proj)
{
	proj->first.y = -proj->height / 2 + HEIGHT / 2;
	proj->last.y = proj->height / 2 + HEIGHT / 2;
	if (proj->first.y < 0)
		proj->first.y = 0;
	if (proj->last.y >= HEIGHT)
		proj->last.y = HEIGHT - 1;
	proj->witdh = proj->height;
	proj->first.x = -proj->witdh / 2 + proj->screen_x;
	proj->last.x = proj->witdh / 2 + proj->screen_x;
	if (proj->first.x < 0)
		proj->first.x = 0;
	if (proj->last.x >= WIDTH)
		proj->last.x = WIDTH - 1;
	if (proj->first.x > proj->last.x || proj->first.y > proj->last.y)
		return (0);
	return (1);
}

static int	project_sprite(t_args *args, t_2_int_vectors coord,		
		t_2_vectors player, t_sprite_proj *proj)
{
	float	relx;
	float	rely;
	float	cam_space_x;
	float	cam_space_y;

	relx = (coord.x + 0.5) - player.x;
	rely = (coord.y + 0.5) - player.y;
	cam_space_x = args->surfaces.enemie.invdet * (args->player.player_dir.y
			* relx - args->player.player_dir.x * rely);
	cam_space_y = args->surfaces.enemie.invdet * (-args->raycast.cam_plane.y
			* relx + args->raycast.cam_plane.x * rely);
	if (cam_space_y <= 0.1)
		return (0);
	proj->camera_depth = cam_space_y;
	proj->screen_x = (WIDTH / 2.0) * (1.0 + cam_space_x / cam_space_y);
	proj->height = abs((int)(HEIGHT / cam_space_y));
	if (proj->height == 0)
		return (0);
	return (check_limits(proj));
}

void	fill_projection_list(t_args *args, t_2_int_vectors coord,
		t_sprite_proj *list, int *list_size)
{
	t_2_vectors		player;
	t_sprite_proj	projection;

	player.x = args->player.player_scaled.x / args->minimap.scale;
	player.y = args->player.player_scaled.y / args->minimap.scale;
	args->surfaces.enemie.invdet = 1.0 / (args->raycast.cam_plane.x
			* args->player.player_dir.y - args->player.player_dir.x
			* args->raycast.cam_plane.y);
	while (args->game.map[coord.y])
	{
		coord.x = 0;
		while (args->game.map[coord.y][coord.x])
		{
			if (args->game.map[coord.y][coord.x] == '3')
			{
				if (project_sprite(args, coord, player, &projection))
				{
					list[*list_size] = projection;
					(*list_size)++;
				}
			}
			coord.x++;
		}
		coord.y++;
	}
}
