/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:49:46 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/26 17:49:46 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "struct.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

t_args	*init_args(void)
{
	t_args	*args;
	int		i;

	i = -1;
	args = malloc(sizeof(t_args));
	if (!args)
		return (NULL);
	args->game.map = NULL;
	while (i++ < NB_CARD - 1)
		args->surfaces.cardinals[i].img_path = NULL;
	return (args);
}

int	main(int argc, char **argv)
{
	t_args	*args;

	if (argc != 2)
		return (error_return(ERROR_ARGS, 1));
	args = init_args();
	if (!args)
		return (1);
	if (parsing(argv[1], args) == 1 )
		return (1);
	if (mlx_initialisation(args) == 1)
		return (1);
	free_args(args);
}
