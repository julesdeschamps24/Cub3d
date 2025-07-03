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

int	main(int argc, char **argv)
{
	t_args	*args;
	int		status;

	status = 0;
	if (argc != 2)
		return (error_return(ERROR_ARGS, 1));
	args = init_args();
	if (!args
		|| parsing(argv[1], args) == 1
		|| mlx_initialisation(args) == 1)
		status = 1;
	free_args(args);
	return (status);
}
