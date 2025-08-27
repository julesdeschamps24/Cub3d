/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_pixels.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 23:57:23 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/17 23:57:23 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "defined_values.h"
#include "struct.h"
#include <math.h>
#include <stdio.h>

void	pixel_put_custom(int x, int y, t_data *img, int color)
{
	char	*pixel_dest;

	if (x > 0 && y > 0 && x < WIDTH && y < HEIGHT)
	{
		pixel_dest = img->addr + (y * img->line_length + x * (img->bpp / 8));
		*(unsigned int *)pixel_dest = color;
	}
}

void draw_line(t_args *args, t_2_vectors start, t_2_vectors end, unsigned int color)
{
	t_2_vectors diff;
	t_2_vectors step;
	int n;
	int i;

	i = 0;
	step.x = end.x - start.x;
	step.y = end.y - start.y;
	diff.x = fabsf(step.x);
	diff.y = fabsf(step.y);
	if (diff.x >= diff.y)
		n = diff.x;
	else
		n = diff.y;
	step.x = step.x / n;
	step.y = step.y / n;
	while (i <= n)
	{
		pixel_put_custom(start.x, start.y, &args->render, color);
		start.x += step.x;
		start.y += step.y;
		++i;
	}
}

unsigned int	get_pixel_color(int x, int y, t_data *img)
{
	char	*pixel;

	if (x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT)
	{
		pixel = img->addr + (y * img->line_length + x * (img->bpp / 8));
		return (*(unsigned int *)pixel);
	}
	return (0x000000);
}

void draw_vert_line(t_args *args, t_3_vectors limits, float step, int texture_x)
{
	int		y;
	float	texture_y;

	y = 0;
	texture_y = 0;
	while (y < limits.y)
	{
		pixel_put_custom(limits.x, y, &args->render, args->surfaces.ceiling_color);
		++y;
	}
	if (limits.y < 0)
		texture_y = step * -limits.y;
	// int y_copy;
	// y_copy = texture_y;
	while (y < limits.z)
	{
		// if(texture_y == y_copy)
			// printf("limit x :%f | y: %d\n", limits.x, y);
		pixel_put_custom(limits.x, y, &args->render, get_pixel_color(texture_x, texture_y, &args->raycast.curr_texture->data));
		texture_y += step;
		++y;
	}
	while (y < HEIGHT)
	{
		pixel_put_custom(limits.x, y, &args->render, args->surfaces.floor_color);
		++y;
	}
}
