/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 02:42:27 by judescha          #+#    #+#             */
/*   Updated: 2025/07/30 03:23:46 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>

static int	valid_entitie(char *file, int *type, int *i)
{
	static bool	entities[2] = {false, false};

	if (ft_strncmp("DOOR", &file[0], 4) == 0 && ft_isspace(file[4]))
	{
		if (entities[0] == true)
			return (error_return(ERR_REDEF, 1));
		entities[0] = true;
		*type = 0;
		*i += 4;
		return (0);
	}
	if (ft_strncmp("ENEMIE", &file[0], 6) == 0 && ft_isspace(file[6]))
	{
		if (entities[1] == true)
			return (error_return(ERR_REDEF, 1));
		entities[1] = true;
		*type = 1;
		*i += 6;
		return (0);
	}
	return (error_return(ERR_INVALID_ID, 1));
}

static int	dir_path(char *file, t_args *args, int type)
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
	if (type == 0)
		args->surfaces.door.path = path;
	else
		args->surfaces.enemie.path = path;
	return (i);
}

static int	fill_entities(char *file, t_args *args, int *i, int type)
{
	int	tmp_i;

	while (ft_isspace(file[*i]))
		(*i)++;
	if (file[*i] == '\0')
		return (error_return(UNWN_ELEMS, -1));
	tmp_i = dir_path(&file[*i], args, type);
	if (tmp_i == -1)
		return (-1);
	*i += tmp_i;
	return (0);
}

static int	extract_entities(char *file, t_args *args)
{
	int	i;
	int	final_i;
	int	type;

	i = 0;
	type = -1;
	final_i = 0;
	while (file[i])
	{
		if (ft_isdigit(file[i]))
			return (final_i);
		if (!ft_isspace(file[i]))
		{
			if (valid_entitie(&file[i], &type, &i) == 1)
				return (-1);
			if (fill_entities(file, args, &i, type) == -1)
				return (-1);
			final_i = i;
		}
		else
			i++;
	}
	return (final_i);
}

int	texture_parsing(char **file, t_args *args)
{
	int	i;

	i = extract_all_identifier(*file, args);
	if (i == -1)
		return (-1);
	*file += i;
	i = extract_entities(*file, args);
	if (i == -1)
		return (-1);
	*file += i;
	return (0);
}
