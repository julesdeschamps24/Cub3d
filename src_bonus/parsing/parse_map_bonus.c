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

#include "parsing_bonus.h"
#include "error_msg_bonus.h"
#include <stdbool.h>

int	is_map_part(char c, bool include_walls,
		bool include_player, bool include_content)
{
	if ((include_walls && c == '1')
		|| (include_content && (c == '0' || c == '2' || c == '3'))
		|| (include_player && (c == 'S' || c == 'N' || c == 'W' || c == 'E')))
		return (1);
	return (0);
}

static int	check_empty_and_skip_spaces(char **file)
{
	int	i;

	i = 0;
	while (ft_isspace((*file)[i]))
	{
		if ((*file)[i] == '\n')
		{
			*file += i + 1;
			i = 0;
			continue ;
		}
		++i;
	}
	if (!(*file)[i])
		return (error_return(ERR_EMPTY_MAP, 1));
	return (0);
}

int	parse_map(t_args *args, char *file)
{
	if (check_empty_and_skip_spaces(&file))
		return (1);
	args->game.map = map_splitter(file);
	if (!args->game.map)
		return (1);
	if (check_map(args->game.map, args))
		return (1);
	return (0);
}
