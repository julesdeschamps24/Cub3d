#include "struct.h"
#include "defined_values.h"
#include "mlx_manager.h"

unsigned int	get_pixel_color(int x, int y, t_data *img)
{
	char	*pixel_dest;

	if (x > 0 && y > 0 && x < WIDTH && y < HEIGHT)
	{
		pixel_dest = img->addr + (y * img->line_length + x * (img->bpp / 8));
		return (*(unsigned int *)pixel_dest);
	}
	return (0xFFFFFF);
}

//0xFFFFFF is walls' color and 0x000000 the void

static bool	is_in_corner(t_args *args, unsigned int *corner, int x, int y)
{
	if ((corner[NORTH] == 0xFFFFFF || corner[NORTH] == 0x000000)
		&& (corner[WEST] == 0xFFFFFF || corner[WEST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	else if ((corner[NORTH] == 0xFFFFFF || corner[NORTH] == 0x000000)
		&& (corner[EST] == 0xFFFFFF || corner[EST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	else if ((corner[SOUTH] == 0xFFFFFF || corner[SOUTH] == 0x000000)
		&& (corner[WEST] == 0xFFFFFF || corner[WEST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
		return (true);
	}
	else if ((corner[SOUTH] == 0xFFFFFF || corner[SOUTH] == 0x000000)
		&& (corner[EST] == 0xFFFFFF || corner[EST] == 0x000000))
	{
		pixel_put_custom(x, y, &args->render[args->current_img], 0x33EEFF);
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
