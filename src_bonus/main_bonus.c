/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:49:46 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/04 00:59:17 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "mlx_manager_bonus.h"
#include "error_msg_bonus.h"
#include "parsing_bonus.h"
#include "free_bonus.h"

int	main(int argc, char **argv)
{
	t_args	*args;

	if (argc != 2)
		return (error_return(ERROR_ARGS, 1));
	args = init_args();
	if (!args
		|| parsing(argv[1], args) == 1
		|| mlx_initialisation(args, 0) == 1)
	{
		free_args(args);
		return (1);
	}
	setup_game(args);
	game_dispatch(args);
	free_args(args);
	return (0);
}
