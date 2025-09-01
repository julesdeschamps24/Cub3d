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
#include "free.h"
#include "struct.h"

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
	if (args->surfaces.door.img_path != NULL
		&& args->surfaces.door.data.img != NULL)
		mlx_destroy_image(args->mlx_ptr, args->surfaces.door.data.img);
	free_img_path(args);
	free_s_array(args->game.map);
	destroy_mlx_pointers(args);
	free(args);
}
