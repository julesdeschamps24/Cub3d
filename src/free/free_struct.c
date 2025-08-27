/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:42 by judescha          #+#    #+#             */
/*   Updated: 2025/08/12 18:23:42 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "defined_values.h"
#include "libft.h"
#include "mlx.h"
#include "struct.h"
#include <stdio.h>
#include <stdlib.h>

static void	destroy_images(t_args *args)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
		if (i < 4)
		{
			if (args->surfaces.cardinals[i].data.img)
				mlx_destroy_image(args->mlx_ptr,
					args->surfaces.cardinals[i].data.img);
		}
		++i;
	}
	if (args->render.img)
		mlx_destroy_image(args->mlx_ptr, args->render.img);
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

static void	free_entite_img(t_entitie *ent)
{
	int	i;

	i = 0;
	if (ent->sprites != NULL)
	{
		while (ent->sprites[i].img_path)
		{
			free(ent->sprites[i].img_path);
			i++;
		}
		free(ent->sprites);
	}
	free(ent->zbuffer);
	ent->nb_img = i;
	free(ent->path);
}

static void	destroy_entitie_img(void *mlx_ptr, t_entitie *ent)
{
	int	i;

	i = 0;
	while (i < ent->nb_img)
	{
		if (ent->sprites[i].data.img)
			mlx_destroy_image(mlx_ptr, ent->sprites[i].data.img);
		++i;
	}
}

static void	free_img_path(t_args *args)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
		if (i < 4)
		{
			if (args->surfaces.cardinals[i].img_path)
				free(args->surfaces.cardinals[i].img_path);
		}
		++i;
	}
	if (args->surfaces.door.img_path != NULL)
		free(args->surfaces.door.img_path);
	if (args->surfaces.enemie.path)
	{
		destroy_entitie_img(args->mlx_ptr, &args->surfaces.enemie);
		free_entite_img(&args->surfaces.enemie);
	}
}

void	free_args(t_args *args)
{
	if (args->surfaces.door.img_path != NULL && args->surfaces.door.data.img != NULL)
		mlx_destroy_image(args->mlx_ptr, args->surfaces.door.data.img);
	free_img_path(args);
	free_s_array(args->game.map);
	destroy_mlx_pointers(args);
	free(args);
}
