/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_cardinal.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 03:27:30 by judescha          #+#    #+#             */
/*   Updated: 2025/07/30 03:27:30 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "defined_values.h"
#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>
#include <unistd.h>

static int	which_identifier(char *id, int *i)
{
	static char	*identifier[6] = {"NO", "SO", "WE", "EA", "F", "C"};
	static bool	exist[6] = {false, false, false, false, false, false};
	int			j;
	int			size;

	j = 0;
	size = 0;
	while (id[size] && !ft_isspace(id[size]))
		size++;
	(*i) += size;
	while (j < 6)
	{
		if (ft_strncmp(identifier[j], id, size) == 0 && ft_isspace(id[size]))
		{
			if (exist[j] == true)
				return (error_return(ERR_REDEF, -1));
			exist[j] = true;
			return (j);
		}
		j++;
	}
	return (error_return(UNWN_ELEMS, -1));
}

static int	cardinal_data(char *file, t_args *args, int id)
{
	int		i;
	int		size;
	char	*path;

	i = 0;
	size = 0;
	while (!ft_isspace(file[size]))
		size++;
	path = malloc(sizeof(char) * (size + 1));
	if (!path)
		return (-1);
	while (i < size)
	{
		path[i] = file[i];
		i++;
	}
	path[i] = '\0';
	args->surfaces.cardinals[id].img_path = path;
	return (i);
}

static bool	fill_surfaces(char *file, t_args *args, int *i, int id)
{
	int	index_check;

	index_check = 0;
	if (id < 4)
	{
		index_check = cardinal_data(&file[(*i)], args, id);
		if (index_check == -1)
			return (false);
		(*i) += index_check;
	}
	else
	{
		index_check = extract_bound(args, &file[(*i)], id);
		if (index_check == -1)
			return (false);
		(*i) += index_check;
	}
	return (true);
}

static int	check_identifier(char *file, int *i, bool *jump_line, int *id)
{
	if (*jump_line == false)
		return (error_return(UNWN_ELEMS, -1));
	*id = which_identifier(&file[*i], i);
	if (*id == -1)
		return (-1);
	while (file[*i] && ft_isspace(file[*i]))
		(*i)++;
	if (file[*i] == '\0')
		return (error_return(UNWN_ELEMS, -1));
	return (0);
}

int	extract_all_identifier(char *file, t_args *args)
{
	int		i;
	int		j;
	int		id;
	bool	jump_line;

	j = 0;
	i = 0;
	jump_line = true;
	while (file[i] && j < 6)
	{
		if (!ft_isspace(file[i]))
		{
			if (check_identifier(file, &i, &jump_line, &id) == -1)
				return (-1);
			if (fill_surfaces(file, args, &i, id) == false)
				return (-1);
			jump_line = false;
			j++;
		}
		if (file[i] == '\n')
			jump_line = true;
		i++;
	}
	return (i);
}
