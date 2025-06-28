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

t_args	*init_args(void)
{
	t_args *args;

	args = malloc(sizeof(t_args));
	if (!args)
		return (NULL);
	args->map = NULL;
}

int	main(int argc, char **argv)
{
	t_args *args;

	if (argc != 2)
		return (error_return(ERROR_ARGS, 1));
	args = init_args();
	if (!args)
		return (1);
	parsing(argv[1], args);
}
