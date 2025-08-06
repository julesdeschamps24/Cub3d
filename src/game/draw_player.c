#include "struct.h"
#include "mlx_manager.h"
#include "cub3d.h"
#include <math.h>

static void	draw_arrow_part(t_2_vectors points, int width, t_args *args, unsigned int color)
{
	int	i;
	int	j;
	t_2_vectors	origin;
	t_2_vectors	final_points;
	t_2_vectors	new_dir;

	origin.x = args->player.player_scaled.x - args->minimap.offset_x;
	origin.y = args->player.player_scaled.y - args->minimap.offset_y;
	final_points.y = points.y * cos(args->player.orientation_rad) + points.x * sin(args->player.orientation_rad);
	final_points.x = points.x * cos(args->player.orientation_rad) - points.y * sin(args->player.orientation_rad);
	new_dir.x = args->player.player_dir.y;
	new_dir.y = -args->player.player_dir.x;
	i = 0;
	while (i <= width)
	{
		j = 0;
		while (j <= width)
		{
			pixel_put_custom(final_points.x + (new_dir.x * j) + origin.x, final_points.y + (new_dir.y * j) + origin.y, &args->render[args->current_img], color);
			++j;
		}
		final_points.y -= args->player.player_dir.y;
		final_points.x -= args->player.player_dir.x;
		++i;
	}
}

static void	draw_arrow(t_args *args)
{
	int			pixel_width;
	int			y;
	int			x;

	y = -3;
	pixel_width = roundf(args->minimap.scale * 0.1f);
	if (!pixel_width)
		pixel_width = 1;
	while (y < 4)
	{
		x = -2;
		while (x < 3)
		{
			if ((y <= 0 && (x == -2 || x == 2))
				|| (y != -3 && y <= 2 && (x == -1 || x == 1))
				|| (y >= -1 && x == 0))
			{
				if (x > 0 || (x == 0 && y < 0))
					draw_arrow_part((t_2_vectors){x * pixel_width - pixel_width * 0.5, y * pixel_width - pixel_width * 0.5}, pixel_width, args, 0xFF0000);
				else	
					draw_arrow_part((t_2_vectors){x * pixel_width - pixel_width * 0.5, y * pixel_width - pixel_width * 0.5}, pixel_width, args, 0xAA0020);
			}
			++x;
		}
		++y;
	}
}

void	draw_player(t_args *args)
{
	int	scaled_x;
	int	scaled_y;
	int	n_y;
	int	n_x;

	if (args->minimap.draw_hitbox == false)
	{
		draw_arrow(args);
		return ;
	}
	n_y = -1 * args->minimap.scale / 6;
	scaled_y = args->player.player_scaled.y - args->minimap.offset_y;
	scaled_x = args->player.player_scaled.x - args->minimap.offset_x;
	while (n_y < args->minimap.scale / 6)
	{
		n_x = -1 * args->minimap.scale / 6;
		while (n_x < args->minimap.scale / 6)
		{
			pixel_put_custom(scaled_x + n_x, scaled_y + n_y, &args->render[args->current_img], 0xFF0000);
			++n_x;
		}
		++n_y;
	}
}

