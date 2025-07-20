#include "cub3d.h"
#include "stdbool.h"
#include "struct.h"
#include <stdio.h>
#include <unistd.h>

//
bool	is_in_corner(t_args *args, unsigned int *corner, int x, int y)
{
	if ((corner[NORTH] == 0xFFFFFF || corner[NORTH] == 0x000000)
		&& (corner[WEST] == 0xFFFFFF || corner[WEST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[0], 0x33EEFF);
		return (true);
	}
	else if ((corner[NORTH] == 0xFFFFFF || corner[NORTH] == 0x000000)
		&& (corner[EST] == 0xFFFFFF || corner[EST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[0], 0x33EEFF);
		return (true);
	}
	else if ((corner[SOUTH] == 0xFFFFFF || corner[SOUTH] == 0x000000)
		&& (corner[WEST] == 0xFFFFFF || corner[WEST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[0], 0x33EEFF);
		return (true);
	}
	else if ((corner[SOUTH] == 0xFFFFFF || corner[SOUTH] == 0x000000)
		&& (corner[EST] == 0xFFFFFF || corner[EST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[0], 0x33EEFF);
		return (true);
	}
	return (false);
}

bool	is_wall(t_args *args, int x, int y)
{
	unsigned int	color;
	unsigned int	corner[4];

	color = get_pixel_color(x, y, &args->render[args->current_img]);
	if (color == 0xFFFFFF || color == 0x000000)
		return (true);
	corner[NORTH] = get_pixel_color(x, (y - 1),
			&args->render[args->current_img]);
	corner[SOUTH] = get_pixel_color(x, (y + 1),
			&args->render[args->current_img]);
	corner[EST] = get_pixel_color((x + 1), y, &args->render[args->current_img]);
	corner[WEST] = get_pixel_color((x - 1), y,
			&args->render[args->current_img]);
	return (is_in_corner(args, corner, x, y));
}

void	draw_rays(t_args *args, int nb_rays)
{
	int	x;
	int	y;
	int	ray_size;
	int	j;

	j = 1;
	while (j < nb_rays + 1)
	{
		ray_size = 0;
		y = args->minimap.scaled_player_y - args->minimap.offset_y;
		x = args->minimap.scaled_player_x - args->minimap.offset_x;
		while (is_wall(args, x, y) == false && ray_size < 60)
		{
			pixel_put_custom(x, y, &args->render[0], 0x33EEFF);
			if(y % 2 == 0)
				x++;
			y--;
			ray_size++;
		}
		j++;
	}
}
