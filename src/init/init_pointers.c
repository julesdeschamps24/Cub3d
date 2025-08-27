/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_pointers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 19:51:24 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/04 01:09:53 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "defined_values.h"
#include "libft.h"
#include "struct.h"

static void	init_pointers(t_args *args)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
		if (i < 4)
		{
			args->surfaces.cardinals[i].data.img = NULL;
			args->surfaces.cardinals[i].img_path = NULL;
		}
		++i;
	}
	args->surfaces.enemie.path = NULL;
	args->surfaces.door.img_path = NULL;
	args->surfaces.door.data.img = NULL;
	args->surfaces.enemie.sprites = NULL;
	args->surfaces.enemie.zbuffer = NULL;
	args->surfaces.enemie.nb_img = 0;
	args->surfaces.enemie.total_sprites = 0;
	args->render.img = NULL;
	args->game.map = NULL;
	args->mlx_ptr = NULL;
	args->win_ptr = NULL;
}

t_args	*init_args(void)
{
	t_args	*args;

	args = malloc(sizeof(t_args));
	if (!args)
		return (NULL);
	ft_bzero(&args->keys, sizeof(t_keys));
	init_pointers(args);
	return (args);
}
