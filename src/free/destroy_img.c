/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy_img.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 01:40:32 by judescha          #+#    #+#             */
/*   Updated: 2025/09/01 01:40:32 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "defined_values.h"
#include "libft.h"
#include "mlx.h"
#include "struct.h"

void	destroy_images(t_args *args)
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

void	destroy_mlx_pointers(t_args *args)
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

void	destroy_entitie_img(void *mlx_ptr, t_entitie *ent)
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
