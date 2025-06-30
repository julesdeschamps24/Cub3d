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

static int	calc_len(char *file)
{
	int	i;

	i = 0;
	while (file[i] && file[i] != '\n')
		++i;
	return (i);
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
		map[row] = ft_substr(&file[i], 0, len);
		if (!map[row])
		{
			while (row > 0)
				free(map[--row]);
			free(map);
			return (1);
		}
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

	map = malloc((count_strings(file) + 1) * sizeof(char *));
	if (!map)
		return (NULL);
	if (split_file(file, map))
		return (NULL);
	return (map);
}
