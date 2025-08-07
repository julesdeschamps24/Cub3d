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

// int	extract_entities(char *file, args)
// {
// }

static bool	map_has_entities(char *file)
{
	int	i;

	i = 0;
	while (file[i])
	{
		if (!ft_isspace(file[i]))
		{
			if (ft_strncmp("DOOR", &file[i], 4) == 0 && ft_isspace(file[i + 4]))
				return (true);
			if (ft_strncmp("SPRITE", &file[i], 6) == 0 && ft_isspace(file[i
						+ 6]))
				return (true);
			return (error_return(ERR_INVALID_ID, true));
		}
		i++;
	}
	return (false);
}

int	texture_parsing(char **file, t_args *args)
{
	int	i;

	i = extract_all_identifier(*file, args);
	if (i == -1)
		return (-1);
	*file += i;
	if (map_has_entities(*file) == true)
	{
		// i = extract_entities(*file, args);
	}
	return (0);
}
