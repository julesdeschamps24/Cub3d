/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 11:16:41 by judescha          #+#    #+#             */
/*   Updated: 2025/07/21 11:16:41 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "parsing.h"
#include "defined_values.h"
#include "error_msg.h"
#include "libft.h"
#include "mlx.h"
#include "mlx_manager.h"
#include "struct.h"
#include <dirent.h>
#include <stdio.h>

static int	init_sprites(t_args *args)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
		args->surfaces.cardinals[i].data.img = mlx_xpm_file_to_image(args->mlx_ptr,
				args->surfaces.cardinals[i].img_path,
				&args->surfaces.cardinals[i].img_w,
				&args->surfaces.cardinals[i].img_h);
		if (args->surfaces.cardinals[i].data.img == NULL)
			return (perror_return(args->surfaces.cardinals[i].img_path, 1));
		args->surfaces.cardinals[i].data.addr = mlx_get_data_addr(args->surfaces.cardinals[i].data.img,
				&args->surfaces.cardinals[i].data.bpp,
				&args->surfaces.cardinals[i].data.line_length,
				&args->surfaces.cardinals[i].data.endian);
		i++;
	}
	return (0);
}

static int	init_render(t_args *args)
{
	args->current_img = 0;
	args->render[0].img = mlx_new_image(args->mlx_ptr, WIDTH, HEIGHT);
	args->render[1].img = mlx_new_image(args->mlx_ptr, WIDTH, HEIGHT);
	if (!args->render[0].img || !args->render[1].img)
		return (1);
	args->render[0].addr = mlx_get_data_addr(args->render[0].img,
			&args->render[0].bpp, &args->render[0].line_length,
			&args->render[0].endian);
	args->render[1].addr = mlx_get_data_addr(args->render[1].img,
			&args->render[1].bpp, &args->render[1].line_length,
			&args->render[1].endian);
	return (0);
}

static void	init_hooks(t_args *args)
{
	mlx_hook(args->win_ptr, DESTROY_WIN, 0L, end_game, args);
	mlx_hook(args->win_ptr, KEY_PRESS, 1L << 0, key_press, args);
	mlx_hook(args->win_ptr, KEY_RELEASE, 1L << 1, key_release, args);
}

int	mlx_initialisation(t_args *args)
{
	args->mlx_ptr = mlx_init();
	if (args->mlx_ptr == NULL)
		return (error_return(ERR_DISPLAY, 1));
	args->win_ptr = mlx_new_window(args->mlx_ptr, WIDTH, HEIGHT,
			"Squid Game 3D");
	if (args->win_ptr == NULL)
		return (1);
	if (init_sprites(args) == 1 || init_render(args) == 1)
		return (1);
	if (args->surfaces.door.path != NULL)
	{
		if (init_entities(args->mlx_ptr, &args->surfaces.door) == 1)
			return (1);
	}
	if (args->surfaces.enemie.path != NULL)
	{
		if (init_entities(args->mlx_ptr, &args->surfaces.enemie) == 1)
			return (1);
	}
	init_hooks(args);
	return (0);
}
