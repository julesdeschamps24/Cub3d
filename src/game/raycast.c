#include "struct.h"
#include "cub3d.h"
#include <stdio.h>
#include <unistd.h>
#include "stdbool.h"

bool is_wall(t_args *args, int x, int y)
{
	unsigned int color;

	color = get_pixel_color(x, y, &args->render[args->current_img]);
	if(color == 0xFFFFFF || color == 0x000000)
	{
		return (true);
	}
	return (false);
}

void draw_rays(t_args *args)
{
	int x;
	int y;
	int i;

	i = 0;
	while(i < 30)
	{
		y = args->game.player_y * args->minimap.scale - args->minimap.offset_y;
		x = args->game.player_x * args->minimap.scale - args->minimap.offset_x;
		y -= i;
		while(is_wall(args, x, y) == false)
		{
			pixel_put_custom(x, y, &args->render[0], 0x33EEFF);
			x--;
			y--;
		}
		i++;
	}
}
