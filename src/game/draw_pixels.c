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

#include "struct.h"
#include "defined_values.h"
#include <stdio.h>

unsigned int get_pixel_color(int x, int y, t_data *img)
{
	char	*pixel_dest;

	if (x > 0 && y > 0 && x < WIDTH && y < HEIGHT)
	{
		pixel_dest = img->addr + (y * img->line_length + x * (img->bpp / 8));
		return (*(unsigned int *)pixel_dest);
	}
	printf("help\n");
	return (0xFFFFFF);
}

void	pixel_put_custom(int x, int y, t_data *img, int color)
{
	char	*pixel_dest;

	if (x > 0 && y > 0 && x < WIDTH && y < HEIGHT)
	{
		pixel_dest = img->addr + (y * img->line_length + x * (img->bpp / 8));
		*(unsigned int *)pixel_dest = color;
	}
}
