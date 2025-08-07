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
		pixel_put_custom(start.x, start.y, &args->render[args->current_img], color);
		start.x += step.x;
		start.y += step.y;
		++i;
	}
}

void draw_vert_line(t_args *args, t_3_vectors limits, unsigned int color)
{
	while (limits.y < limits.z)
	{
		pixel_put_custom(limits.x, limits.y, &args->render[args->current_img], color);
		++limits.y;
	}
}

void draw_roof_and_floor(t_args *args)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT * 0.5)
	{
		x = 0;
		while (x < WIDTH)
		{
			pixel_put_custom(x, y, &args->render[args->current_img], args->surfaces.ceiling_color);
			++x;
		}
		++y;
	}
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			pixel_put_custom(x, y, &args->render[args->current_img], args->surfaces.floor_color);
			++x;
		}
		++y;
	}

}
