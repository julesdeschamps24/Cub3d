/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_content.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 06:38:27 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/30 06:38:27 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "error_msg.h"
#include <stdbool.h>

static int	check_closed(bool *is_closed, int row, int i, char **map)
{
	if (map[row][i] == '1')
		*is_closed = true;
	else if (map[row][i] == ' ')
		*is_closed = false;
	else if (is_map_part(map[row][i], false, true, true) &&
			(*is_closed == 0
			|| !map[row][i + 1]
			|| map[row][i + 1] == ' '
			|| !map[row + 1]
			|| row == 0
			|| i >= (int)ft_strlen(map[row - 1])
			|| (i < (int)ft_strlen(map[row - 1]) && map[row - 1][i] == ' ')
			|| i >= (int)ft_strlen(map[row + 1])
			|| (i < (int)ft_strlen(map[row + 1]) && map[row + 1][i] == ' ')))
		return (0);
	return (1);
}

static bool	check_player(char c, t_args *args, int y, int x)
{
	if (is_map_part(c, false, true, false))
	{
		args->game.player_x = x;
		args->game.player_y = y;
		args->game.player_direction = c;
		return (false);
	}
	return (true);
}

static int	final_map_checks(t_args *args, char map_elem,
	bool is_entity, bool is_door)
{
	if (is_map_part(map_elem, false, true, true))
		return (error_return(ERR_TOO_MANY_PLAYERS, 1));
	else if (map_elem)
		return (error_return(ERR_INVALID_ID, 1));
	else if (is_entity == true && args->surfaces.enemie.path == NULL)
		return (error_return(NO_TEXT_ENT, 1));
	else if (is_door == true && args->surfaces.door.img_path == NULL)
		return (error_return(NO_TEXT_DOOR, 1));
	return (0);
}

static int	map_check_routine(t_args *args, char **map,
		int row, bool *search_player)
{
	int		i;
	bool	is_closed;
	bool	is_door;
	bool	is_entity;

	i = 0;
	is_closed = false;
	is_door = false;
	is_entity = false;
	while (map[row][i] == ' '
		|| is_map_part(map[row][i], true, *search_player, true))
	{
		if (!check_closed(&is_closed, row, i, map))
			return (error_return(ERR_NOT_CLOSED, 1));
		if (*search_player)
			*search_player = check_player(map[row][i], args, row, i);
		if (map[row][i] == '2')
			is_door = true;
		else if (map[row][i] == '3')
			is_entity = true;
		++i;
	}
	return (final_map_checks(args, map[row][i], is_entity, is_door));
}

int	check_map(char **map, t_args *args)
{
	int		row;
	bool	search_player;

	search_player = true;
	row = 0;
	while (map[row])
	{
		if (map_check_routine(args, map, row, &search_player))
			return (1);
		++row;
	}
	if (search_player)
		return (error_return(ERR_NO_PLAYER, 1));
	return (0);
}
