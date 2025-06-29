/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 01:51:59 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/29 01:51:59 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "error_msg.h"

static int	is_map_part(char c)
{
	if (c == '1' || c == '0' || c == 'S' || c == 'N' || c == 'W' || c == 'E')
		return (1);
	return (0);
}

static int	check_closed(int *is_closed, char c, char c_next)
{
	if (c == '1')
		*is_closed = 1;
	else if (c == ' ')
		*is_closed = 0;
	else if ((*is_closed == 0 && c == '0')
		|| (c == '0' && (!c_next || c_next == ' ')))
		return (error_return(ERR_NOT_CLOSED, 0));
}

static int	check_horizontal(char **map)
{
	int	i;
	int	row;
	int	is_closed;

	is_closed = -1;
	row = 0;
	while (map[row])
	{
		i = 0;
		while (map[row][i] == ' ' || is_map_part(map[row][i]))
		{
			if (!check_closed(&is_closed, map[row][i]))
				return (-1);
			++i;
		}
		if (map[row][i])
			return (error_return(ERR_INVALID_ID, -1));
		++row;
	}
	return (0);
}

static int	check_vertical(char **map)
{
	int	i;
	int	row;
	int	is_closed;

	is_closed = -1;
	i = 0;
	while (map[row] && map[row][i])
	{
		row = 0;
		while (map[row] && i < ft_strlen(map[row]))
			++row;
		while (map[row] && (map[row][i] == ' ' || is_map_part(map[row][i])))
		{
			if (map[row][i] == '1')
				is_closed *= -1;
			else if (is_closed == -1 && map[row][i] == '0')
				return (error_return(ERR_NOT_CLOSED, 1))
			++row;
		}
		if (map[row])
			return (error_return(ERR_INVALID_ID, 1));
		++i;
	}
}

static int	check_map(char **map)
{
}

int	parse_map(t_args *args, char *file)
{
	int	i;

	while (ft_isspace(file[i]))
	{
		if (file[i] == '\n')
			file += i;
		++i;
	}
	args->map = ft_split(file, '\n');
	if (!args->map)
		return (1);
	check_map(args->map);
}
