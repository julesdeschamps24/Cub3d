/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_input.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacha <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 00:51:23 by sacha             #+#    #+#             */
/*   Updated: 2025/07/04 01:12:39 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"
#include "defined_values.h"
#include "cub3d.h"

int	process_keys(int keycode, t_args *args)
{
	if (keycode == ECHAP)
		end_game(args);
	if(keycode == 'w')
		args->game.player_y -= 1;
	if(keycode == 's')
		args->game.player_y += 1;
	if(keycode == 'a')
		args->game.player_x -= 1;
	if(keycode == 'd')
		args->game.player_x += 1;
	return (0);
}
