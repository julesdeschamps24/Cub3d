/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_management.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 22:18:52 by judescha          #+#    #+#             */
/*   Updated: 2025/08/25 22:18:52 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "defined_values.h"
#include "mlx_manager.h"
#include "raycasting.h"
#include "struct.h"
#include <stdio.h>
#include <sys/time.h>

static int	get_curr_sprite_index(t_args *args)
{
	long int	time;
	int			frame_num;

	time = now_ms();
	frame_num = ((time / ENEMY_FRAME_MS) % args->surfaces.enemie.nb_img);
	return (frame_num);
}

static void	draw_sprite_column(t_args *args, t_sprite *spr, int texture_x,
		t_sprite_proj *proj)
{
	int				row_offset;
	int				texture_y;
	unsigned int	color;
	int				y_screen;

	y_screen = proj->first.y;
	while (y_screen <= proj->last.y)
	{
		row_offset = y_screen - (HEIGHT / 2) + proj->height / 2;
		texture_y = (row_offset * spr->img_h) / proj->height;
		if (texture_y < 0 || texture_y >= spr->img_h)
		{
			y_screen++;
			continue ;
		}
		color = get_pixel_color(texture_x, texture_y, &spr->data);
		if (color != (unsigned int)args->surfaces.enemie.transparent_color)
			pixel_put_custom(proj->first.x, y_screen, &args->render, color);
		y_screen++;
	}
}

static void	draw_stripes(t_args *args, t_sprite *spr, float *zbuf,
		t_sprite_proj *proj)
{
	int	spr_px_pos;
	int	texture_x;

	while (proj->first.x <= proj->last.x)
	{
		if (zbuf[proj->first.x] > 0
			&& proj->camera_depth >= zbuf[proj->first.x])
		{
			proj->first.x++;
			continue ;
		}
		spr_px_pos = proj->first.x - (proj->screen_x - proj->witdh / 2);
		texture_x = (spr_px_pos * spr->img_w) / proj->witdh;
		if ((spr_px_pos < 0 || spr_px_pos >= proj->witdh) || (texture_x < 0
				|| texture_x >= spr->img_w))
		{
			proj->first.x++;
			continue ;
		}
		draw_sprite_column(args, spr, texture_x, proj);
		proj->first.x++;
	}
}

static void	sort_sprite_list(t_sprite_proj *list, int list_size)
{
	int				i;
	int				imax;
	int				j;
	t_sprite_proj	tmp;

	i = 0;
	while (i < list_size - 1)
	{
		imax = i;
		j = i + 1;
		while (j < list_size)
		{
			if (list[j].camera_depth > list[imax].camera_depth)
				imax = j;
			j++;
		}
		if (imax != i)
		{
			tmp = list[i];
			list[i] = list[imax];
			list[imax] = tmp;
		}
		i++;
	}
}

void	render_sprites(t_args *args)
{
	int				sprite_index;
	int				list_size;
	int				i;
	t_sprite_proj	*projection_list;
	t_2_int_vectors	coord;

	coord.y = 0;
	list_size = 0;
	projection_list = (t_sprite_proj *)malloc(sizeof(t_sprite_proj)
			* args->surfaces.enemie.total_sprites);
	if (!projection_list)
		return ;
	fill_projection_list(args, coord, projection_list, &list_size);
	sort_sprite_list(projection_list, list_size);
	sprite_index = get_curr_sprite_index(args);
	i = 0;
	while (i < list_size)
	{
		draw_stripes(args, &args->surfaces.enemie.sprites[sprite_index],
			args->surfaces.enemie.zbuffer, &projection_list[i]);
		i++;
	}
	free(projection_list);
}
