#include "libft.h"
#include "struct.h"
#include "defined_values.h"

static void	destroy_images(t_args *args)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
//		if (args->surfaces.entities[i].data.img)
//			mlx_destroy_image(args->mlx_ptr, args->surfaces.entities[i].data.img);
		if (i < 4)
		{
			if (i < 2)
			{
				if (args->render[i].img)
					mlx_destroy_image(args->mlx_ptr, args->render[i].img);
			}
			if (args->surfaces.cardinals[i].data.img)
				mlx_destroy_image(args->mlx_ptr,
					args->surfaces.cardinals[i].data.img);
		}
		++i;
	}
//	if (args->surfaces.door.data.img)
//		mlx_destroy_image(args->mlx_ptr, args->surfaces.door.data.img);
}

static void	destroy_mlx_pointers(t_args *args)
{
	destroy_images(args);
	if (args->win_ptr)
		mlx_destroy_window(args->mlx_ptr, args->win_ptr);
	if (args->mlx_ptr)
	{
		mlx_destroy_display(args->mlx_ptr);
		free(args->mlx_ptr);
	}

}

static void	free_img_path(t_args *args)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
//		if (args->surfaces.entities[i].img_path)
//			free(args->surfaces.entities[i].img_path);
		if (i < 4)
		{
			if (args->surfaces.cardinals[i].img_path)
				free(args->surfaces.cardinals[i].img_path);
		}
		++i;
	}
//	if (args->surfaces.door.img_path)
//		free(args->surfaces.door.img_path);
}

void	free_args(t_args *args)
{
	free_img_path(args);
	free_s_array(args->game.map);
	destroy_mlx_pointers(args);
	free(args);
}
