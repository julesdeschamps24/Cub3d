#include "struct.h"
#include "cub3d.h"

int	render(t_args *args)
{
	draw_minimap(args);
	draw_rays(args, 75);
	draw_player(args);
	mlx_put_image_to_window(args->mlx_ptr, args->win_ptr, args->render[args->current_img].img, 0, 0);
	return (0);
}

int	game_dispatch(t_args *args)
{
	mlx_loop_hook(args->mlx_ptr, render, args);
	mlx_clear_window(args->mlx_ptr, args->win_ptr);
	mlx_loop(args->mlx_ptr);
	return (0);
}
