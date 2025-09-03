/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_splitter.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 05:10:59 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/30 05:10:59 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"
#include "error_msg_bonus.h"

static int	calc_len(char *file)
{
	int	i;

	i = 0;
	while (file[i] && file[i] != '\n')
		++i;
	return (i);
}

static int	free_map(char **map, int last_row)
{
	while (last_row > 0)
		free(map[--last_row]);
	free(map);
	return (1);
}

static int	split_file(char *file, char **map)
{
	int	i;
	int	row;
	int	len;

	row = 0;
	i = 0;
	while (file[i])
	{
		len = calc_len(&file[i]);
		if (len >= 1000)
		{
			ft_printf_err("%s", ERR_MAP_TOO_BIG);
			return (free_map(map, row));
		}
		map[row] = ft_substr(&file[i], 0, len);
		if (!map[row])
			return (free_map(map, row));
		++row;
		i += len;
		if (file[i])
			++i;
	}
	map[row] = NULL;
	return (0);
}

static int	count_strings(char *file)
{
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (file[i])
	{
		if (file[i] == '\n')
			++count;
		++i;
	}
	if (i == 0 || file[i - 1] != '\n')
		++count;
	return (count);
}

char	**map_splitter(char *file)
{
	char	**map;
	int		rows;

	rows = (count_strings(file));
	if (rows >= 1000)
	{
		ft_printf_err("%s", ERR_MAP_TOO_BIG);
		return (NULL);
	}
	map = malloc((rows + 1) * sizeof(char *));
	if (!map)
		return (NULL);
	if (split_file(file, map))
		return (NULL);
	return (map);
}
