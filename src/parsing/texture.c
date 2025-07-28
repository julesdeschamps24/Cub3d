/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 02:42:27 by judescha          #+#    #+#             */
/*   Updated: 2025/07/29 01:12:05 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>

int	go_to_bound_color(char *file, int i, char bound)
{
	while (file[i])
	{
		if ((file[i] == bound && ft_isspace(file[i + 1]) == true))
		{
			i++;
			while (file[i] && ft_isspace(file[i]))
				i++;
			if (file[i] == '\0')
				return (error_return(ERR_COLOR_RANGE, 1));
			return (i);
		}
		i++;
	}
	return (error_return(MISS_TEXTURE, -1));
}

static int	find_identifier(char *id, char *file, t_args *args, int j)
{
	int i;
	int size;

	size =  ft_strlen(id);
	i = 0;
	while(file[i])
	{
		if(file[i] == id[0] && ft_strncmp(&file[i], id, size) == 0)
		{
			// printf("%s\n", &file[i]);
			if(size == 1)
				extract_bound(args, &file[i + 2], id[0]);		
			if(size == 2)
				cardinal_data(&file[i + 2], args, j);
			return (i);
		}
		i++;
	}		
	return (0);
}

int	extract_all_identifier(char *file, t_args *args)
{
	int		j;
	char	*identifier[6] = {"NO", "SO", "WE", "EA", "F", "C"};
	int		id[6] = {0, 0, 0, 0, 0, 0};
	int		bigger;

	j = 0;
	bigger = 0;
	while (j < 6)
	{
		id[j] = find_identifier(identifier[j], file, args, j);
		if(id[j] > bigger)
			bigger = id[j];
		j++;
	}
	return (bigger);
}

int	texture_parsing(char **file, t_args *args)
{
	int	i;

	//ne checke pas les erreurs
	//ne checke pas si il y a des valeurs ou des identifier qui ne devraient pas exister
	//n'avance pas jusqu'au dernier char du parsing des identifier
	i = extract_all_identifier(*file, args);
	i += 12;
	// printf("%s\n", &(*file)[i]);
	// for (int j = 0; j != 4; ++j)
	// {
		// printf("%s\n", args->surfaces.cardinals[j].img_path);
	// }
	// printf("C: %d\n", args->surfaces.ceiling_color);
	// printf("F: %d\n", args->surfaces.floor_color);
	*file += i;
	return (0);
}
